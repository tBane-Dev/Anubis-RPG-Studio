#include "Editors/ModelsEditor/MainMenu.hpp"
#include "Components/MainMenu/MenuButton.hpp"
#include "Controls/OptionWithIcon.hpp"
#include "EditorsManager.hpp"
#include "Editors/ModelsEditor/Editor.hpp"
#include "Editors/MapEditor/Editor.hpp"

namespace ModelsEditor {

	MainMenu::MainMenu() : Components::MainMenu() {
		_file = std::make_shared<Components::MenuButton>(std::make_shared<MainMenu>(*this), L"File");
		_render = std::make_shared<Components::MenuButton>(std::make_shared<MainMenu>(*this), L"Render");
		_settings = std::make_shared<Components::MenuButton>(std::make_shared<MainMenu>(*this), L"Settings");

		_menu_boxes.push_back(_file);
		_menu_boxes.push_back(_render);
		_menu_boxes.push_back(_settings);


		for (auto& mb : _menu_boxes) {
			mb->_onclick_func = [this, mb]() {
				hideMenu();
				openMenuButton(mb);
				};
		}

		// FILE

		_file_back_to_map_editor = std::make_shared<Controls::OptionWithIcon>(
			L"Back to map editor",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			L"Esc"
		);

		_file_import = std::make_shared<Controls::OptionWithIcon>(
			L"Import model",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			L"Ctrl+I"
		);

		_file_export = std::make_shared<Controls::OptionWithIcon>(
			L"Export model",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			L"Ctrl+E"
		);

		_file_back_to_map_editor->_onclick_func = []() {
			Main::editor_manager->pop_back();
			ModelsEditor::editor = nullptr;
			MapEditor::editor->createPalette();
			MapEditor::editor->_map->addSounds();
			};

		_file_exit = std::make_shared<Controls::OptionWithIcon>(
			L"Exit",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\exit.png"), // TO-DO
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\exit.png") // TO-DO
		);

		_file_import->setActive(false);
		_file_export->setActive(false);

		_file->addOption(_file_back_to_map_editor);
		_file->addOption(_file_import);
		_file->addOption(_file_export);
		_file->addOption(_file_exit);

		// RENDER

		_render_colliders = std::make_shared<Controls::OptionWithCheckbox>(L"Colliders", Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked_hover.png"), L"C");
		_render_colliders->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\checked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\checked_hover.png"));
		_render_colliders->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\big_checked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\big_checked_hover.png"));
		_render_colliders->_checkbox->setValue(1);

		_render_colliders->_checkbox->_onclick_func = [this]() {
			ModelsEditor::editor->_preview_panel->_scene->setRenderColliders(Anubis::RenderCollidersType(_render_colliders->_checkbox->_value));
			};

		//

		_render_skeleton = std::make_shared<Controls::OptionWithCheckbox>(L"Skeleton", Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked_hover.png"), L"V");
		_render_skeleton->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\checked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\checked_hover.png"));

		_render_skeleton->_checkbox->_onclick_func = [this]() {
			ModelsEditor::editor->_preview_panel->_scene->setRenderSkeletons(_render_skeleton->_checkbox->_value == 1);
		};

		_render->addOption(_render_colliders);
		_render->addOption(_render_skeleton);

		// POSITIONING

		setPosition(sf::Vector2i(0, 0));
	}
		
	MainMenu::~MainMenu() {

	}

	void MainMenu::handleEvent(const sf::Event& event) {
		Components::MainMenu::handleEvent(event);

		if (Anubis::GUI_manager->Shortcut_Key == sf::Keyboard::Key::Unknown) {
			if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && kp->code == sf::Keyboard::Key::Escape) {
				_file_back_to_map_editor->click();
			}

			if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && kp->code == sf::Keyboard::Key::C) {
				_render_colliders->_checkbox->nextValue();
			}

			if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && kp->code == sf::Keyboard::Key::V) {
				_render_skeleton->_checkbox->nextValue();
			}
		}
	}

	void MainMenu::update() {

		Components::MainMenu::update();

	}
}