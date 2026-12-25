#include "Editors/MapEditor/Editor.hpp"
#include "DebugLog.hpp"
#include "PrefabsManager.hpp"
#include "WindowsManager.hpp"
#include "History.hpp"
#include <SFML/OpenGL.hpp>
#include "3D/Model3D.hpp"
#include "3D/Mesh3D.hpp"
#include "ShadersManager.hpp"
#include "3D/OpenGLBuffers.hpp"

namespace MapEditor {

	Editor::Editor() {

	}

	Editor::~Editor() {

	}

	void Editor::createScene() {

		_scene = std::make_shared<Anubis::Scene>();
	
		auto size = Anubis::render_window->getSize();
		if (!_scene->createPickingBuffer(size.x, size.y)) {
			DebugError(L"Failed to create Picking Buffer");
			exit(0);
		}

		if (!_scene->initializeModel3DShaders()) {
			DebugError(L"Failed to Initialize Model3D Shaders");
			exit(0);
		}
	}

	void Editor::createMap(int width, int height) {

		_map = std::make_shared<Map>();

		_map->create(width, height);

		// swamp (terrain 3), positions and radius in world units
		_map->drawCircle(sf::Vector2f(24.f * 16.f, 28.f * 16.f), 256.f, 3);
		_map->drawCircle(sf::Vector2f(48.f * 16.f, 16.f * 16.f), 256.f, 3);
		_map->drawCircle(sf::Vector2f(42.f * 16.f, 28.f * 16.f), 256.f, 3);
	}	

	void Editor::createCursorOnMap() {
		_cursor_on_map = std::make_shared<CursorOnMap>();
	}

	void Editor::createGameObjects() {
		_game_objects = std::make_shared<PlacedGameObjects>();
	}

	void Editor::createCamera() {

		_camera = std::make_shared<CameraOnMap>();

		_camera->_position = sf::Vector2f((float)(_map->getRect().size.x / 2), (float)(_map->getRect().size.y / 2));
		_camera->update();
	}

	void Editor::setVisibleChunks() {
		_map->setVisibleChunks();
		
		auto& placedGameObjectsOnScreen = MapEditor::editor->_game_objects->_placedGameObjectsOnScreen;

		for (const auto& selectedObject : MapEditor::editor->_cursor_on_map->_selectedObjects) {

			auto object = selectedObject->_object;
			if (!object || object->_type == ObjectType::Water)
				continue;

			if (std::find(placedGameObjectsOnScreen.begin(), placedGameObjectsOnScreen.end(), object) == placedGameObjectsOnScreen.end()) {
				placedGameObjectsOnScreen.emplace_back(selectedObject->_object);
			}
		}

		// Remove invisible models from scene
		std::erase_if(_scene->_models,
			[&](const std::shared_ptr<Anubis::Model3D>& model)
			{
				return std::find_if(placedGameObjectsOnScreen.begin(), placedGameObjectsOnScreen.end(),
					[&](const std::shared_ptr<PlacedGameObject>& object)
					{
						return object && object->_model == model;
					}) == placedGameObjectsOnScreen.end();
			});
	}

	void Editor::createMainMenu() {
		_main_menu = std::make_shared<MainMenu>();
	}

	void Editor::createPalette() {
		_palette = std::make_shared<Palette>();
	}

	void Editor::cursorHover() {

		Main::Editor::cursorHover();

		if (Main::windows_manager->get_back())
			return;

		if (_main_menu->_state != Components::MainMenuStates::Closed) {
			_main_menu->cursorHover();
			return;
		}

		_map->cursorHover();
		_palette->cursorHover();
		_main_menu->cursorHover();
	}

	void Editor::handleEvent(const sf::Event& event) {

		if (Main::windows_manager->get_back())
			return;

		if(const auto& kp = event.getIf<sf::Event::KeyPressed>(); kp && kp->code == sf::Keyboard::Key::Delete) {
			
			if (!_cursor_on_map->_selectedObjects.empty()) {

				// waters are removed from the map, the other objects from the chunks
				std::vector<std::shared_ptr<SelectedPlacedGameObject>> removedObjects;
				std::vector<std::shared_ptr<Water>> removedWaters;

				for(auto& selectedObject : _cursor_on_map->_selectedObjects) {
					if (std::shared_ptr<Water> water = std::dynamic_pointer_cast<Water>(selectedObject->_object)) {
						removedWaters.push_back(water);
						continue;
					}

					if (auto object = selectedObject->_object) {
						_game_objects->removeGameObject(object);
						for(auto& chunk : _map->_chunks) {
							chunk->removePlacedGameObject(object);
						}
						removedObjects.push_back(selectedObject);
					}
				}

				if (!removedObjects.empty()) {
					std::shared_ptr<RemoveGameObjectsOnMap> step = std::make_shared<RemoveGameObjectsOnMap>(removedObjects);
					history->addStep(step);
				}

				for (auto& selected : _cursor_on_map->_selectedObjects) {
					selected->_object->_isSelected = false;
				}
				_cursor_on_map->_selectedObjects.clear();

				for (auto& water : removedWaters) {
					WaterState state = water->getState();
					_map->removeWater(water);
					std::shared_ptr<EditWater> step = std::make_shared<EditWater>(water, state, true, state, false);
					history->addStep(step);
				}
				return;
			}
			
		}

		_main_menu->handleEvent(event);

		if (_main_menu->_state != Components::MainMenuStates::Closed)
			return;

		// Middle-button panning keeps the grabbed terrain point under the cursor (also for y != 0).
		if (const auto* mbp = event.getIf<sf::Event::MouseButtonPressed>(); mbp && mbp->button == sf::Mouse::Button::Middle) {
			_scene->_panPlaneY = _cursor_on_map->_isOnTerrain ? _cursor_on_map->_worldPosition.y : 0.f;
		}

		_camera->handleEvent(event);
		_scene->handleEvent(event);

		_map->handleEvent(event);
		_cursor_on_map->handleEvent(event);
		_palette->handleEvent(event);


	}

	void Editor::update() {

		_main_menu->update();
		_palette->update();

		_camera->update();

		_cursor_on_map->update();

		_map->update();
		_game_objects->update();

		_scene->update();
	}

	void Editor::draw() {

		_camera->setView();

		Anubis::render_window->resetGLStates();

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glDepthMask(GL_TRUE);
		glClearDepth(1.0);
		glClear(GL_DEPTH_BUFFER_BIT);

		_scene->setViewport();
		_scene->setProjection();
		_scene->setCamera();

		// map terrain with shadows
		_map->updatePlantsShadows();
		_scene->renderShadowMap();
		_map->draw();

		// SFML in Map::draw() changed the states - the depth of the terrain stays (hills hide the models)
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glDepthMask(GL_TRUE);

		_scene->setViewport();
		_scene->setProjection();
		_scene->setCamera();

		_scene->draw();

		// plants 
		_map->drawPlants();

		// waters at the end - transparent, they use the depth of the terrain and of the models
		_scene->setViewport();
		_scene->setProjection();
		_scene->setCamera();

		GLfloat viewMatrix[16];
		GLfloat projectionMatrix[16];
		glGetFloatv(GL_MODELVIEW_MATRIX, viewMatrix);
		glGetFloatv(GL_PROJECTION_MATRIX, projectionMatrix);

		_map->drawWaters(sf::Glsl::Mat4(viewMatrix), sf::Glsl::Mat4(projectionMatrix));
		Anubis::GL::bindVertexArray(0);

		Anubis::render_window->resetGLStates();

		_cursor_on_map->draw();

		Anubis::GUI_manager->setView();
		_main_menu->draw();
		_palette->draw();
	}

	std::shared_ptr<Editor> editor = nullptr;
}