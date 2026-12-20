#include "Editors/ModelsEditor/PreviewPanel.hpp"
#include "Editors/ModelsEditor/Editor.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"
#include "DebugLog.hpp"
#include "PrefabsManager.hpp"
#include "Windows/FileDialog/FileDialog.hpp"
#include "ShadersManager.hpp"
#include "Cursor.hpp"
#include "SFML/OpenGL.hpp"
#include "3D/Colliders/Collider.hpp"
#include "3D/Colliders/SphereCollider.hpp"
#include "3D/Colliders/CuboidCollider.hpp"

namespace ModelsEditor {

	PreviewPanel::PreviewPanel(sf::Vector2i margin) : Panel(sf::Vector2i(912, 712 + 60), sf::Vector2i(420 + margin.x, ModelsEditor::editor->_main_menu->getSize().y + margin.y + 128)) {

		_title = std::make_unique<sf::Text>(basicFont, L"Preview", 20);
		_title->setFillColor(basic_text_color);
		_title->setPosition(sf::Vector2f(_rect.position.x + 16, _rect.position.y + 16));

		_sceneRect.size = sf::Vector2i(512 + 256 + 64, 512 + 128 + 32);
		_sceneRect.position = sf::Vector2i(getPosition().x + 32, getPosition().y + _title->getFont().getLineSpacing(20) + 24 + 16);
		
		_scene = std::make_shared<Anubis::Scene>();
		_scene->initializeModel3DShaders();
		_scene->setCameraCanMove(false);
		_scene->setRenderColliders(Anubis::RenderCollidersType::Wireframe);
		_scene->setRenderSkeletons(false);
		_scene->setSelectingModels(false);
		_scene->setSelectingColliders(true);
 
		sf::Vector2i topLeft = Anubis::render_window->mapCoordsToPixel(sf::Vector2f(_sceneRect.position));
		sf::Vector2i bottomRight = Anubis::render_window->mapCoordsToPixel(sf::Vector2f(_sceneRect.position + _sceneRect.size));
		_scenePixelRect = sf::IntRect(topLeft, bottomRight - topLeft);
		_scene->_viewport = _scenePixelRect;

		loadModel(nullptr);

		_lastMousePosition = sf::Vector2i(-1, -1);

		_selectedCollider = nullptr;
		_selectedColliderIsMoving = false;
	}

	PreviewPanel::~PreviewPanel() {

	}

	void PreviewPanel::loadModel(std::shared_ptr<Anubis::Model3D> model) {

		// TO-DO
		//std::ostringstream ss;
		//ss << std::fixed << std::setprecision(3) << 0.125f;
		//std::string text = ss.str();
		//std::wstring intervalText(text.begin(), text.end());
		//_i->setText(intervalText);

		_scene->_models.clear();
		
		_model = nullptr;
		_modelRadius = 1.f;

		if (Anubis::prefabs_manager->_prefabs.empty()) return;
		if (!model) return;

		sf::Vector3f boundsMin;
		sf::Vector3f boundsMax;
		bool hasBounds = false;

		for (auto& mesh : model->_meshes) {
			if (!mesh || !mesh->_geometry || !mesh->_geometry->_hasBounds)
				continue;

			sf::Vector3f mn = mesh->_geometry->_boundsMin;
			sf::Vector3f mx = mesh->_geometry->_boundsMax;

			if (!hasBounds) {
				boundsMin = mn;
				boundsMax = mx;
				hasBounds = true;
				continue;
			}

			boundsMin = sf::Vector3f(std::min(boundsMin.x, mn.x), std::min(boundsMin.y, mn.y), std::min(boundsMin.z, mn.z));
			boundsMax = sf::Vector3f(std::max(boundsMax.x, mx.x), std::max(boundsMax.y, mx.y), std::max(boundsMax.z, mx.z));
		}

		if (!hasBounds)
			return;

		_model = model;
		_scene->addModel(_model);

		_model->setScene(_scene);
		_model->_isSelectable = true;
		_model->_scale = 1.f;
		_model->_rotation = Anubis::Quaternion(1.f, 0.f, 0.f, 0.f);

		if (!_model->_animations.empty())
			_model->playAnimation(0, true);

		// skinned model: move the bind pose bounds by the average joint matrix (global * inverseBind)
		if (!_model->_skins.empty()) {
			Anubis::Skin3D& skin = _model->_skins[0];
			Anubis::Matrix4 average{};
			int count = 0;

			for (std::size_t i = 0; i < skin._joints.size() && i < skin._inverseBindMatrices.size(); i++) {
				Anubis::Matrix4& global = _model->_nodes[skin._joints[i]]._globalMatrix;
				Anubis::Matrix4& inverseBind = skin._inverseBindMatrices[i];

				for (int column = 0; column < 4; column++)
					for (int row = 0; row < 4; row++)
						for (int k = 0; k < 4; k++)
							average[column * 4 + row] += global[k * 4 + row] * inverseBind[column * 4 + k];

				count++;
			}

			if (count > 0) {
				for (int i = 0; i < 16; i++)
					average[i] /= (float)count;

				sf::Vector3f newMin(1e30f, 1e30f, 1e30f);
				sf::Vector3f newMax(-1e30f, -1e30f, -1e30f);

				for (int i = 0; i < 8; i++) {
					float x = (i & 1) ? boundsMax.x : boundsMin.x;
					float y = (i & 2) ? boundsMax.y : boundsMin.y;
					float z = (i & 4) ? boundsMax.z : boundsMin.z;

					sf::Vector3f p(
						average[0] * x + average[4] * y + average[8] * z + average[12],
						average[1] * x + average[5] * y + average[9] * z + average[13],
						average[2] * x + average[6] * y + average[10] * z + average[14]
					);

					newMin = sf::Vector3f(std::min(newMin.x, p.x), std::min(newMin.y, p.y), std::min(newMin.z, p.z));
					newMax = sf::Vector3f(std::max(newMax.x, p.x), std::max(newMax.y, p.y), std::max(newMax.z, p.z));
				}

				boundsMin = newMin;
				boundsMax = newMax;
			}
		}

		sf::Vector3f center = (boundsMin + boundsMax) * 0.5f;
		sf::Vector3f size = boundsMax - boundsMin;

		_modelRadius = 0.5f * std::sqrt(size.x * size.x + size.y * size.y + size.z * size.z);
		if (_modelRadius <= 0.f) _modelRadius = 1.f;

		_model->_position = -center;

		float distance = _modelRadius * 1.1f / std::sin(_scene->_fovY * 0.5f * 3.14159265f / 180.f);

		_scene->_cameraXAngle = 15.f;
		_scene->_cameraYAngle = 0.f;
		_scene->updateCameraRotation();

		std::array<float, 16> m = _scene->_camera->_rotation.matrix();

		_scene->_camera->_position = sf::Vector3f(m[2], m[6], m[10]) * distance;

		_scene->_cameraRadius = distance;
		_scene->_cameraZoom = 1.f;
		_scene->_panPlaneY = 0.f;

	}

	void PreviewPanel::drawModel() {

		if (!_model)
			return;

		if (_scenePixelRect.size.x <= 0 || _scenePixelRect.size.y <= 0)
			return;

		int glY = (int)Anubis::render_window->getSize().y - (_scenePixelRect.position.y + _scenePixelRect.size.y);

		glEnable(GL_SCISSOR_TEST);
		glScissor(_scenePixelRect.position.x, glY, _scenePixelRect.size.x, _scenePixelRect.size.y);
		glViewport(_scenePixelRect.position.x, glY, _scenePixelRect.size.x, _scenePixelRect.size.y);

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glDepthMask(GL_TRUE);
		glClear(GL_DEPTH_BUFFER_BIT);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();

		float aspect = (float)_scenePixelRect.size.x / (float)_scenePixelRect.size.y;
		float halfHeight = _scene->_nearPlane * std::tan(_scene->_fovY * 0.5f * 3.14159265f / 180.f);
		float halfWidth = halfHeight * aspect;

		glFrustum(-halfWidth, halfWidth, -halfHeight, halfHeight, _scene->_nearPlane, _scene->_farPlane);

		_scene->setCamera();
		_scene->draw();

	}

	void PreviewPanel::setTextInputsRange() {

	}

	void PreviewPanel::setCameraAngle(float yAngle) {
		_scene->_cameraYAngle = yAngle;
		_scene->updateCameraRotation();

		std::array<float, 16> m = _scene->_camera->_rotation.matrix();
		float distance = _scene->_cameraRadius / _scene->_cameraZoom;

		_scene->_camera->_position = sf::Vector3f(m[2], m[6], m[10]) * distance;
	}

	void PreviewPanel::drawSelectedColider() {
		if (_selectedCollider) {

			if (!_model)
				return;

			sf::Shader::bind(nullptr);
			glDisable(GL_DEPTH_TEST);
			glDisable(GL_TEXTURE_2D);
			glLineWidth(2.0f);
			glColor4f(0.2f, 1.0f, 0.2f, 0.35f);

			glMatrixMode(GL_MODELVIEW);
			glPushMatrix();
			glTranslatef(_model->_position.x, _model->_position.y, _model->_position.z);

			std::array<float, 16> rotation = _model->_rotation.matrix();
			glMultMatrixf(rotation.data());
			glScalef(_model->_scale, _model->_scale, _model->_scale);

			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			glBegin(GL_TRIANGLES);
			glColor4f(0.2f, 1.0f, 0.2f, 0.35f);
			std::vector<sf::Vector3f> triangles = _selectedCollider->getTriangles();
			for (auto& point : triangles)
				glVertex3f(point.x, point.y, point.z);
			glEnd();

			glDisable(GL_BLEND);

			std::vector<sf::Vector3f> lines = _selectedCollider->getLines();

			glColor4f(0.2f, 1.0f, 0.2f, 1.0f);
			glBegin(GL_LINES);
			for (auto& point : lines)
				glVertex3f(point.x, point.y, point.z);
			glEnd();

			glPopMatrix();
			glEnable(GL_DEPTH_TEST);
		}
	}

	

	void PreviewPanel::cursorHover() {
		Components::Panel::cursorHover();

		_scene->cursorHover();
	}

	void PreviewPanel::handleEvent(const sf::Event& event) {
		Components::Panel::handleEvent(event);

		_scene->handleEvent(event);

		if (const auto* mp = event.getIf<sf::Event::MouseButtonPressed>(); mp && mp->button == sf::Mouse::Button::Left) {
			if (_model && _selectedCollider && _scenePixelRect.contains(Cursors::cursor->_position)) {
				if(std::find(_model->_colliders.begin(), _model->_colliders.end(), _selectedCollider) == _model->_colliders.end())
					_model->addCollider(_selectedCollider);
				_selectedCollider = nullptr;
				ModelsEditor::editor->_colliders_panel->_sphere->_isSelected = false;
				ModelsEditor::editor->_colliders_panel->_cuboid->_isSelected = false;
			}
		}

		if (const auto* mp = event.getIf<sf::Event::MouseButtonPressed>(); mp && mp->button == sf::Mouse::Button::Right) {
			if (_selectedCollider) {
				_selectedCollider = nullptr;
				ModelsEditor::editor->_colliders_panel->_sphere->_isSelected = false;
				ModelsEditor::editor->_colliders_panel->_cuboid->_isSelected = false;
			}
		}

		if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && (kp->code == sf::Keyboard::Key::Enter || kp->code == sf::Keyboard::Key::Space)) {
			if (_model && _selectedCollider) {
				if (std::find(_model->_colliders.begin(), _model->_colliders.end(), _selectedCollider) == _model->_colliders.end())
					_model->addCollider(_selectedCollider);
				_selectedCollider = nullptr;
				ModelsEditor::editor->_colliders_panel->_sphere->_isSelected = false;
				ModelsEditor::editor->_colliders_panel->_cuboid->_isSelected = false;
			}
		}

		if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && kp->code == sf::Keyboard::Key::Escape) {
			if (_model && _selectedCollider) {
				if (std::find(_model->_colliders.begin(), _model->_colliders.end(), _selectedCollider) == _model->_colliders.end())
					_model->addCollider(_selectedCollider);
				_selectedCollider = nullptr;
				ModelsEditor::editor->_colliders_panel->_sphere->_isSelected = false;
				ModelsEditor::editor->_colliders_panel->_cuboid->_isSelected = false;
				Anubis::GUI_manager->Shortcut_Key = sf::Keyboard::Key::Escape;
			}
		}

		if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && kp->code == sf::Keyboard::Key::Delete) {
			if (_model && _selectedCollider) {
				std::erase(_model->_colliders, _selectedCollider);
				_selectedCollider = nullptr;
				ModelsEditor::editor->_colliders_panel->_sphere->_isSelected = false;
				ModelsEditor::editor->_colliders_panel->_cuboid->_isSelected = false;
				Anubis::GUI_manager->Shortcut_Key = sf::Keyboard::Key::Delete;

			}
		}

		if (const auto* mp = event.getIf<sf::Event::MouseButtonPressed>(); mp && mp->button == sf::Mouse::Button::Left) {
			
			_selectedCollider = _scene->_hoveredCollider;

			if (_selectedCollider) {
				_selectedColliderIsMoving = true;
			}
		}

		if (const auto* mr = event.getIf<sf::Event::MouseButtonReleased>(); mr && mr->button == sf::Mouse::Button::Left) {
			_selectedColliderIsMoving = false;
		}

		// reset collider position
		if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && (kp->code == sf::Keyboard::Key::Num0 || kp->code == sf::Keyboard::Key::Numpad0) && _selectedCollider) _selectedCollider->_position = sf::Vector3f(0,0,0);

		// directions of camera
		if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && (kp->code == sf::Keyboard::Key::Num1 || kp->code == sf::Keyboard::Key::Numpad1)) setCameraAngle(0.0f);
		if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && (kp->code == sf::Keyboard::Key::Num2 || kp->code == sf::Keyboard::Key::Numpad2)) setCameraAngle(90.0f);
		if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && (kp->code == sf::Keyboard::Key::Num3 || kp->code == sf::Keyboard::Key::Numpad3)) setCameraAngle(180.0f);
		if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && (kp->code == sf::Keyboard::Key::Num4 || kp->code == sf::Keyboard::Key::Numpad4)) setCameraAngle(270.0f);
	}

	void PreviewPanel::update() {
		Components::Panel::update();

		if (_selectedCollider) {
			std::array<float, 16> m = _scene->_camera->_rotation.matrix();

			sf::Vector3f right(m[0], 0.0f, m[8]);
			sf::Vector3f forward(-m[2], 0.0f, -m[10]);

			if (right.length() > 0.0f) right = right.normalized();
			if (forward.length() > 0.0f) forward = forward.normalized();

			float step = 0.001f;
			sf::Vector3f move(0.0f, 0.0f, 0.0f);

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) move.y += step;
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) move.y -= step;
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) move += right * step;
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) move -= right * step;
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::PageUp)) move += forward * step;
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::PageDown)) move -= forward * step;

			_selectedCollider->_position += move / _model->_scale;
		}
		
		sf::Vector2i mousePosition = Cursors::cursor->_position;

		if (_selectedCollider && _selectedColliderIsMoving && mousePosition != _lastMousePosition) {

			_lastMousePosition = mousePosition;

			sf::Vector3f origin, dir;

			if (_scenePixelRect.contains(mousePosition) && _scene->screenToRay(mousePosition, origin, dir)) {
				float depth = 1.0f;
				glReadPixels(mousePosition.x, (int)Anubis::render_window->getSize().y - mousePosition.y - 1, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);

				sf::Vector3f hit;
				if (!_scene->unprojectDepth(mousePosition, depth, hit)) {
					std::array<float, 16> m = _scene->_camera->_rotation.matrix();
					sf::Vector3f normal(m[2], m[6], m[10]);
					float t = (_model->_position - origin).dot(normal) / dir.dot(normal);
					hit = origin + dir * t;
				}

				_selectedCollider->_position = (hit - _model->_position) / _model->_scale;
			}
		}

		_scene->update();

		if (_model) {
			_model->update();
		}

	}

	void PreviewPanel::draw() {
		Components::Panel::draw();
		
		// draw title
		Anubis::render_window->draw(*_title);

		// draw checkerboard
		sf::RectangleShape rect(sf::Vector2f(_sceneRect.size));
		rect.setFillColor(sf::Color::White);
		rect.setPosition(sf::Vector2f(_sceneRect.position));
		sf::RenderStates states;
		states.shader = &*Anubis::shaders_manager->checkerboard_shader;
		Anubis::shaders_manager->checkerboard_shader->setUniform("rectPos", rect.getPosition());
		Anubis::render_window->draw(rect, states);

		// draw model
		drawModel();

		// draw new Collider
		if (_selectedCollider && _selectedCollider != _scene->_hoveredCollider)
			drawSelectedColider();

		glDisable(GL_SCISSOR_TEST);
		Anubis::render_window->resetGLStates();
	}
}