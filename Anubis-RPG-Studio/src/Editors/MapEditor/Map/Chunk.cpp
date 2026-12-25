#include "Editors/MapEditor/Map/Chunk.hpp"
#include "Theme.hpp"
#include "Editors/MapEditor/Editor.hpp"
#include "RenderWindow.hpp"
#include "ShadersManager.hpp"
#include "Time.hpp"
#include "DebugLog.hpp"
#include "3D/OpenGLBuffers.hpp"
#include <cstdint>
#include <algorithm>
#include <cmath>
#include "Components/Palette/Palette.hpp"
#include "Noise.hpp"
#include "PrefabsManager.hpp"

namespace MapEditor {

	Chunk::Chunk(int x, int y) {

		_coords.x = x;
		_coords.y = y;

		_isVisible = false;
		_gameObjectsOnMap.clear();
		_gameObjectsOnMapRect = getRect();

		std::wstring text = std::to_wstring(_coords.x) + L"x" + std::to_wstring(_coords.y);
		
		_coordsText = std::make_unique<sf::Text>(basicFont, text, 24);
		_coordsText->setFillColor(basic_text_color);

		fill(2, 0.f);
	}

	Chunk::~Chunk() {

	}


	bool Chunk::operator<(const Chunk& other) const {
		if (_coords.x == other._coords.x)
			return _coords.y < other._coords.y;
		return _coords.x < other._coords.x;
	}

	float Chunk::getSize() {
		return float(tilesCols * Tile::tileSize);
	}

	float Chunk::getHeightStep() {
		return getSize() / float(heightsCols - 1);
	}

	float Chunk::getWeightStep() {
		return getSize() / float(weightsCols - 1);
	}

	sf::Vector2f Chunk::getWorldPosition() {
		return sf::Vector2f(float(_coords.x) * getSize(), float(_coords.y) * getSize());
	}

	void Chunk::fill(int terrain, float height) {

		_heights.assign(heightsCols * heightsCols, height);
		_weights.assign(weightsCols * weightsCols * terrainsCount, 0);

		terrain = std::clamp(terrain, 0, terrainsCount - 1);

		for (int i = 0; i < weightsCols * weightsCols; i++)
			_weights[i * terrainsCount + terrain] = 255;
	}

	// weights in any scale - they are normalized to the sum 255
	void Chunk::setWeights(int point, std::array<float, 8> weights) {

		float sum = 0.f;
		int biggest = 0;

		for (int i = 0; i < terrainsCount; i++) {
			weights[i] = std::max(weights[i], 0.f);
			sum += weights[i];

			if (weights[i] > weights[biggest])
				biggest = i;
		}

		if (sum <= 0.f) {
			weights.fill(0.f);
			weights[0] = 1.f;
			sum = 1.f;
		}

		int total = 0;

		for (int i = 0; i < terrainsCount; i++) {
			int value = (int)(weights[i] / sum * 255.f + 0.5f);
			_weights[point * terrainsCount + i] = (std::uint8_t)value;
			total += value;
		}

		// the rounding rest goes to the biggest terrain
		_weights[point * terrainsCount + biggest] = (std::uint8_t)(int(_weights[point * terrainsCount + biggest]) + 255 - total);
	}

	// empty mask for the plant (if the chunk does not have it yet)
	void Chunk::addPlantMask(int plant) {

		if ((int)_plants.size() <= plant)
			_plants.resize(plant + 1);

		if (_plants[plant].empty())
			_plants[plant].assign(weightsCols * weightsCols, 0);
	}

	// blades of all plants in one mesh. The mask says how many blades grow in a cell (4 x 4 world units).
	void Chunk::generatePlants() {
		
		_plantsModels.clear();

		if (!_isVisible)
			return;

		int bladesPerCell = 5;
		int parts = 3;
		float grassHeight = 10.f;

		sf::Vector2f position = getWorldPosition();
		float step = getWeightStep();
		int cells = weightsCols - 1;

		for (int p = 0; p < (int)_plants.size(); p++) {

			if (_plants[p].empty())
				continue;

			std::vector<Anubis::Vertex3D> vertices;
			std::vector<std::uint32_t> indices;
			
			std::vector<Anubis::Vertex3D> headVertices;
			std::vector<std::uint32_t> headIndices;
			bool isReed = Anubis::prefabs_manager->_plants[p]->_plantType == Prefabs::PlantType::Reed;

			float plantHeight = grassHeight * Anubis::prefabs_manager->_plants[p]->_height;
			float plantWidth = grassHeight * Anubis::prefabs_manager->_plants[p]->_width;
			float plantBend = plantHeight * Anubis::prefabs_manager->_plants[p]->_bend;
			float density = (float)Anubis::prefabs_manager->_plants[p]->_count / 100.f;	// 100 = full grass

			for (int y = 0; y < cells; y++) {
				for (int x = 0; x < cells; x++) {

					// mask of the cell = average of its 4 points
					float mask = float(
						_plants[p][y * weightsCols + x] +
						_plants[p][y * weightsCols + x + 1] +
						_plants[p][(y + 1) * weightsCols + x] +
						_plants[p][(y + 1) * weightsCols + x + 1]
						) / (4.f * 255.f);

					if (mask <= 0.f)
						continue;

					// the same cell of the world always gets the same blades
					int cellX = _coords.x * cells + x;
					int cellY = _coords.y * cells + y;

					for (int b = 0; b < bladesPerCell; b++) {

						// every blade gets other pixel of the noise (far from each other)
						int k = p * bladesPerCell + b;
						float bx = (float)cellX * 74.f + (float)k * 26.f;
						float bz = (float)cellY * 46.f + (float)k * 58.f;

						float localX = (float(x) + Anubis::getNoise(bx, bz, 0)) * step;
						float localZ = (float(y) + Anubis::getNoise(bx, bz, 1)) * step;
						float worldX = position.x + localX;
						float worldZ = position.y + localZ;

						// less mask = less blades (thin edges of the grass), noise makes groups
						float noiseDensity = Anubis::getNoise(worldX + 401.f, worldZ + 157.f, 3);
						if (Anubis::getNoise(bx, bz, 2) >= mask * density * (0.4f + 0.9f * noiseDensity))
							continue;

						float groundY = getHeight(worldX, worldZ);

						float angle = (Anubis::getNoise(worldX + 173.f, worldZ + 291.f, 0) + (Anubis::getNoise(bx, bz, 3) - 0.5f) * 0.3f) * 6.2831853f;
						float height = plantHeight * (0.4f + 0.6f * mask) * (0.6f + 0.3f * Anubis::getNoise(worldX, worldZ, 0) + 0.1f * Anubis::getNoise(bx + 1000.f, bz + 1000.f, 0));
						float width = plantWidth * (0.05f + 0.03f * Anubis::getNoise(worldX, worldZ, 2));
						float bend = plantBend * (0.1f + 0.3f * Anubis::getNoise(worldX, worldZ, 1));
						float u = Anubis::getNoise(worldX * 4.f, worldZ * 4.f, 3);

						if (isReed) {
							int seed = (int)(u * 10000.f);
							Anubis::addReed(vertices, indices, headVertices, headIndices, sf::Vector3f(localX, groundY, localZ), sf::Vector2f(position.x + localX, position.y + localZ), height, width * 0.8f, Anubis::prefabs_manager->_plants[p]->_bend, seed);
						}
						else
							Anubis::addGrassBlade(vertices, indices, sf::Vector3f(localX, groundY, localZ), height, angle, bend, width, u, parts);
					}
				}
			}

			if (vertices.empty())
			continue;

			std::shared_ptr<Anubis::Model3D> model = std::make_shared<Anubis::Model3D>();

			std::shared_ptr<Anubis::Mesh3D> mesh = std::make_shared<Anubis::Mesh3D>();
			mesh->uploadToGPU(vertices, indices);
			mesh->setTexture(Anubis::prefabs_manager->_plants[p]->_texture);
			model->addMesh(mesh);

			if (!headVertices.empty()) {
				std::shared_ptr<Anubis::Mesh3D> heads = std::make_shared<Anubis::Mesh3D>();
				heads->uploadToGPU(headVertices, headIndices);
				heads->setTexture(Anubis::prefabs_manager->_plants[p]->_headTexture);
				model->addMesh(heads);
			}

			float wind = 0.04f;
			if (isReed) {
				wind = 0.08f;
			}
				

			model->_position = sf::Vector3f(position.x, 0.f, position.y);
			model->_windStrength = wind * Anubis::prefabs_manager->_plants[p]->_bend / plantHeight;
			model->_windHeight = plantHeight;
			model->_noiseStrength = 1.f;
			model->_haveShadows = true;
			model->_castsShadow = isReed;
			_plantsModels.push_back(model);
		}
	}

	// height of a point of the grid, points outside this chunk are taken from the neighbours
	float Chunk::getHeightPoint(int x, int y) {

		if (x >= 0 && y >= 0 && x < heightsCols && y < heightsCols)
			return _heights[y * heightsCols + x];

		sf::Vector2f position = getWorldPosition();
		float step = getHeightStep();

		return MapEditor::editor->_map->getHeight(position.x + float(x) * step, position.y + float(y) * step);
	}

	// height on the surface, the same triangles as in generateVertexBuffer()
	float Chunk::getHeight(float x, float z) {

		sf::Vector2f position = getWorldPosition();
		float step = getHeightStep();

		float fx = std::clamp((x - position.x) / step, 0.f, float(heightsCols - 1));
		float fz = std::clamp((z - position.y) / step, 0.f, float(heightsCols - 1));

		int x0 = std::min((int)fx, heightsCols - 2);
		int z0 = std::min((int)fz, heightsCols - 2);

		float tx = fx - float(x0);
		float tz = fz - float(z0);

		float leftTop = _heights[z0 * heightsCols + x0];
		float rightTop = _heights[z0 * heightsCols + x0 + 1];
		float leftBottom = _heights[(z0 + 1) * heightsCols + x0];
		float rightBottom = _heights[(z0 + 1) * heightsCols + x0 + 1];

		if (tz > tx)
			return leftTop + (rightBottom - leftBottom) * tx + (leftBottom - leftTop) * tz;

		return leftTop + (rightTop - leftTop) * tx + (rightBottom - rightTop) * tz;
	}

	void Chunk::updateSplatTextures() {

		if (_weights.size() != weightsCols * weightsCols * terrainsCount)
			return;

		std::vector<std::vector<std::uint8_t>> pixels(2, std::vector<std::uint8_t>(weightsCols * weightsCols * 4, 0));

		for (int i = 0; i < weightsCols * weightsCols; i++) {
			for (int t = 0; t < terrainsCount; t++)
				pixels[t / 4][i * 4 + t % 4] = _weights[i * terrainsCount + t];
		}

		if (_splatTextures.size() != 2) {
			_splatTextures.clear();

			for (int i = 0; i < 2; i++) {
				std::shared_ptr<sf::Texture> splatTexture = std::make_shared<sf::Texture>();

				if (!splatTexture->resize(sf::Vector2u((unsigned int)weightsCols, (unsigned int)weightsCols))) {
					DebugError(L"Cannot create a splat texture");
					_splatTextures.clear();
					return;
				}

				splatTexture->setSmooth(true);	// linear filtering = smooth weights between the points
				_splatTextures.push_back(splatTexture);
			}
		}

		for (int i = 0; i < 2; i++)
			_splatTextures[i]->update(pixels[i].data());
	}

	void Chunk::generateVertexBuffer() {

		if (!MapEditor::editor || !MapEditor::editor->_map)
			return;

		if (_heights.size() != heightsCols * heightsCols) {
			DebugError(L"Cannot generate a chunk without heights");
			return;
		}

		std::shared_ptr<Anubis::Mesh3D> mesh = std::make_shared<Anubis::Mesh3D>();

		std::vector<Anubis::Vertex3D> vertices;
		std::vector<std::uint32_t> indices;
		vertices.reserve(heightsCols * heightsCols);
		indices.reserve((heightsCols - 1) * (heightsCols - 1) * 6);

		sf::Vector2f position = getWorldPosition();
		float step = getHeightStep();
		float weightStep = getWeightStep();

		for (int y = 0; y < heightsCols; y++) {
			for (int x = 0; x < heightsCols; x++) {

				float xx = position.x + float(x) * step;
				float zz = position.y + float(y) * step;
				float yy = _heights[y * heightsCols + x];

				// normal from the neighbour heights (also from the neighbour chunks)
				float nx = getHeightPoint(x - 1, y) - getHeightPoint(x + 1, y);
				float nz = getHeightPoint(x, y - 1) - getHeightPoint(x, y + 1);
				float ny = 2.f * step;
				float length = std::sqrt(nx * nx + ny * ny + nz * nz);

				// texcoord = position in the splat texture (texel centers are the weight points)
				float u = (float(x) * step / weightStep + 0.5f) / float(weightsCols);
				float v = (float(y) * step / weightStep + 0.5f) / float(weightsCols);

				vertices.emplace_back(xx, yy, zz, nx / length, ny / length, nz / length, u, v);
			}
		}

		for (int y = 0; y < heightsCols - 1; y++) {
			for (int x = 0; x < heightsCols - 1; x++) {

				std::uint32_t index = (std::uint32_t)(y * heightsCols + x);
				std::uint32_t below = index + (std::uint32_t)heightsCols;

				indices.push_back(index);
				indices.push_back(below);
				indices.push_back(below + 1);

				indices.push_back(index);
				indices.push_back(below + 1);
				indices.push_back(index + 1);
			}
		}

		mesh->uploadToGPU(vertices, indices);

		if (!mesh->_geometry || mesh->_geometry->_indexCount == 0)
			return;

		_mesh = std::move(mesh);
	}

	sf::IntRect Chunk::getRect() {

		sf::IntRect rect;
		rect.position.x = _coords.x * tilesCols * Tile::tileSize;
		rect.position.y = _coords.y * tilesRows * Tile::tileSize;
		rect.size.x = tilesCols * Tile::tileSize;
		rect.size.y = tilesRows * Tile::tileSize;

		return rect;
	}


	void Chunk::calculatePlacedGameObjectRect() {

		_gameObjectsOnMapRect = getRect();

		for (auto& object : _gameObjectsOnMap) {


			if (object->_type == ObjectType::Monster)
				continue;

			if (!object->_model)
				continue;

			int minX, minY, maxX, maxY;
			float radius = object->_model->getRadius();

			minX = object->_position.x - radius;
			minY = object->_position.y - radius;
			maxX = object->_position.x + radius;
			maxY = object->_position.y + radius;

			if (minX < _gameObjectsOnMapRect.position.x) { _gameObjectsOnMapRect.size.x += _gameObjectsOnMapRect.position.x - minX; _gameObjectsOnMapRect.position.x = minX; }
			if (minY < _gameObjectsOnMapRect.position.y) { _gameObjectsOnMapRect.size.y += _gameObjectsOnMapRect.position.y - minY; _gameObjectsOnMapRect.position.y = minY; }
			if (maxX > _gameObjectsOnMapRect.position.x + _gameObjectsOnMapRect.size.x) _gameObjectsOnMapRect.size.x = maxX - _gameObjectsOnMapRect.position.x;
			if (maxY > _gameObjectsOnMapRect.position.y + _gameObjectsOnMapRect.size.y) _gameObjectsOnMapRect.size.y = maxY - _gameObjectsOnMapRect.position.y;
		}
	}

	sf::IntRect Chunk::getPlacedGameObjectsRect() {
		return _gameObjectsOnMapRect;
	}

	void Chunk::addPlacedGameObject(std::shared_ptr<PlacedGameObject> object) {
		_gameObjectsOnMap.push_back(object);
		calculatePlacedGameObjectRect();
	}

	void Chunk::removePlacedGameObject(std::shared_ptr<PlacedGameObject> object) {
		std::erase_if(_gameObjectsOnMap, [&](const std::shared_ptr<PlacedGameObject>& obj) {
			return obj == object;
			});

		calculatePlacedGameObjectRect();
	}

	void Chunk::setVisible() {

		if (_isVisible) 
			return;

		_isVisible = true;
		MapEditor::editor->_map->_visibleChunks.push_back(shared_from_this());

		// new visible chunk (was not visible before) generates plants
		if (_plantsModels.empty())
			generatePlants();

		for (auto& placedGameObject : _gameObjectsOnMap) {
			if (placedGameObject) {
				MapEditor::editor->_game_objects->addGameObject(placedGameObject);
			};
		}
	}

	void Chunk::drawCoords() {
		float padding = 8.f;

		sf::Vector2f position(_coords.x * tilesCols * Tile::tileSize + padding, _coords.y * tilesRows * Tile::tileSize + padding);

		_coordsText->setPosition(sf::Vector2f(0.f, 0.f));
		Anubis::shaders_manager->ghost_chunk_shader->setUniform("position", position);

		sf::RenderStates states;
		states.shader = &*Anubis::shaders_manager->ghost_chunk_shader;

		Anubis::render_window->draw(*_coordsText, states);
	}

	void Chunk::draw() {

		if (!_mesh || !_mesh->_geometry || !Anubis::GL::bindVertexArray)
			return;

		const auto& geometry = *_mesh->_geometry;

		if (geometry._vertexArray == 0 || geometry._indexCount == 0)
			return;

		// Map::draw() binds the terrain shader and the terrain atlas once for all chunks.
		// Splat textures are different for every chunk: units 2 and 3.
		if (_splatTextures.size() == 2) {
			Anubis::GL::activeTexture(0x84C2); // GL_TEXTURE2
			glBindTexture(GL_TEXTURE_2D, _splatTextures[0]->getNativeHandle());
			Anubis::GL::activeTexture(0x84C3); // GL_TEXTURE3
			glBindTexture(GL_TEXTURE_2D, _splatTextures[1]->getNativeHandle());
			Anubis::GL::activeTexture(0x84C0); // GL_TEXTURE0
		}

		Anubis::GL::bindVertexArray(geometry._vertexArray);
		glDrawElements(GL_TRIANGLES, geometry._indexCount, GL_UNSIGNED_INT, nullptr);
	}

}
