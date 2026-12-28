#include "Editors/PrefabsEditor/MainMenu.hpp"
#include "Components/MainMenu/MenuButton.hpp"
#include "Controls/OptionWithIcon.hpp"
#include "EditorsManager.hpp"
#include "Editors/PrefabsEditor/Editor.hpp"
#include "Editors//MapEditor/Editor.hpp"
#include "Editors/MapEditor/Map/Map.hpp"

namespace PrefabsEditor {

	MainMenu::MainMenu() : Components::MainMenu() {
		_file = std::make_shared<Components::MenuButton>(std::make_shared<MainMenu>(*this), L"File");
		_tools = std::make_shared<Components::MenuButton>(std::make_shared<MainMenu>(*this), L"Tools");
		_settings = std::make_shared<Components::MenuButton>(std::make_shared<MainMenu>(*this), L"Settings");

		_menu_boxes.push_back(_file);
		_menu_boxes.push_back(_tools);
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
			PrefabsEditor::editor = nullptr;
			MapEditor::editor->_map->addSounds();
			};

		_file_import = std::make_shared<Controls::OptionWithIcon>(
			L"Import Prefab",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"), // TO-DO
			L"Ctrl+I"
		);

		_file_export = std::make_shared<Controls::OptionWithIcon>(
			L"Export Prefab",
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
}