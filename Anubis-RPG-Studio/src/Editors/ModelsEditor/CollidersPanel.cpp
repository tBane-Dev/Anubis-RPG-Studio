#include "Editors/ModelsEditor/CollidersPanel.hpp"
#include "Editors/ModelsEditor/Editor.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"
#include "DebugLog.hpp"
#include "3D/Colliders/SphereCollider.hpp"
#include "3D/Colliders/CuboidCollider.hpp"

namespace ModelsEditor {

	CollidersPanel::CollidersPanel(sf::Vector2i margin) : Panel(sf::Vector2i(520, 192), sf::Vector2i(1332 + margin.x, ModelsEditor::editor->_main_menu->getSize().y + margin.y + 192 + 160 + 356)) {

		_title = std::make_unique<sf::Text>(basicFont, L"Colliders", 20);
		_title->setFillColor(basic_text_color);
		_title->setPosition(sf::Vector2f(_rect.position.x + 16, _rect.position.y + 16));

		loadModel(nullptr);

		_sphere = std::make_shared<Controls::ButtonWithTextAndSprite>(
			L"Sphere",
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_inactive.png"),
			sf::Vector2i(getPosition().x + (getSize().x - 192) / 2 - 104, getPosition().y + (getSize().y - 64) / 2 + 16)
		);

		_cuboid = std::make_shared<Controls::ButtonWithTextAndSprite>(
			L"Cuboid",
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_inactive.png"),
			sf::Vector2i(getPosition().x + (getSize().x - 192) / 2 + 104, getPosition().y + (getSize().y - 64) / 2 + 16)
		);

		_sphere->_onclick_func = [this]() {

			_sphere->_isSelected = !_sphere->_isSelected;
			_cuboid->_isSelected = false;

			std::shared_ptr<PreviewPanel> preview = ModelsEditor::editor->_preview_panel;
			if (!_sphere->_isSelected) {
				preview->_selectedCollider = nullptr;
				return;
			}

			if (preview->_model && (preview->_selectedCollider == nullptr || preview->_selectedCollider->_type != Anubis::ColliderType::Sphere)) {
				std::shared_ptr<Anubis::SphereCollider> sphere = std::make_shared<Anubis::SphereCollider>();
				float r = preview->_model->getRadius() * 0.5f;
				sphere->_radius = sf::Vector3f(r, r, r);
				preview->_selectedCollider = sphere;
			}
		};

		_cuboid->_onclick_func = [this]() {
			_cuboid->_isSelected = !_cuboid->_isSelected;
			_sphere->_isSelected = false;

			std::shared_ptr<PreviewPanel> preview = ModelsEditor::editor->_preview_panel;
			if (!_cuboid->_isSelected) {
				preview->_selectedCollider = nullptr;
				return;
			}

			if (preview->_model && (preview->_selectedCollider == nullptr || preview->_selectedCollider->_type != Anubis::ColliderType::Cuboid)) {
				std::shared_ptr<Anubis::CuboidCollider> cuboid = std::make_shared<Anubis::CuboidCollider>();
				cuboid->_size.x = preview->_model->getRadius() * 0.5f;
				cuboid->_size.y = preview->_model->getRadius() * 0.5f;
				cuboid->_size.z = preview->_model->getRadius() * 0.5f;
				preview->_selectedCollider = cuboid;
			}
		};
	}

	CollidersPanel::~CollidersPanel() {

	}

	void CollidersPanel::loadModel(std::shared_ptr<Anubis::Model3D> model) {

	}

	void CollidersPanel::cursorHover() {
		Components::Panel::cursorHover(); 

		_sphere->cursorHover();
		_cuboid->cursorHover();
	}

	void CollidersPanel::handleEvent(const sf::Event& event) {
		Components::Panel::handleEvent(event);

		_sphere->handleEvent(event);
		_cuboid->handleEvent(event);
	}

	void CollidersPanel::update() {

		if (!editor)
			return;

		Components::Panel::update();

		_sphere->update();
		_cuboid->update();

	}

	void CollidersPanel::draw() {
		Components::Panel::draw();

		Anubis::render_window->draw(*_title);

		_sphere->draw();
		_cuboid->draw();

	}
}