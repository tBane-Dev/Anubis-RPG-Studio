#include "Editors/BuildingsEditor/MainMenu.hpp"
#include "Components/MainMenu/MenuButton.hpp"
#include "Controls/OptionWithIcon.hpp"
#include "EditorsManager.hpp"
#include "Editors/BuildingsEditor/Editor.hpp"
#include "DebugLog.hpp"
#include "Editors//MapEditor/Editor.hpp"
#include "Editors/MapEditor/Map/Map.hpp"

namespace BuildingsEditor {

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

		_file_back_to_map_editor->_onclick_func = []() {
			Main::editor_manager->pop_back();
			BuildingsEditor::editor = nullptr;
			MapEditor::editor->_map->addSounds();
			};

		_file_import = std::make_shared<Controls::OptionWithIcon>(
			L"Import building",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			L"Ctrl+I"
		);

		_file_export = std::make_shared<Controls::OptionWithIcon>(
			L"Export building",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			L"Ctrl+E"
		);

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

		_render_grid = std::make_shared<Controls::OptionWithCheckbox>(L"Grid", Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked_hover.png"));
		_render_grid->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\checked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\checked_hover.png"));
		_render_grid->_checkbox->setValue(1);

		_render_walls_look = std::make_shared<Controls::OptionWithCheckbox>(L"Walls Look", Anubis::textures_manager->getTexture(L"assets\\tex\\BuildingsEditor\\main_menu\\walls_1.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\BuildingsEditor\\main_menu\\walls_1_hover.png"));
		_render_walls_look->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\BuildingsEditor\\main_menu\\walls_2.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\BuildingsEditor\\main_menu\\walls_2_hover.png"));
		_render_walls_look->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\BuildingsEditor\\main_menu\\walls_3.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\BuildingsEditor\\main_menu\\walls_3_hover.png"));
		_render_walls_look->_checkbox->setValue(1);

		_render->addOption(_render_grid);
		_render->addOption(_render_walls_look);

		// POSITIONING
		setPosition(sf::Vector2i(0, 0));
	}

	MainMenu::~MainMenu() {

	}

	void MainMenu::handleEvent(const sf::Event& event) {
		Components::MainMenu::handleEvent(event);

		if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp && kp->code == sf::Keyboard::Key::Escape) {
			_file_back_to_map_editor->click();
		}
	}

	void MainMenu::update() {
		Components::MainMenu::update();
	}
}