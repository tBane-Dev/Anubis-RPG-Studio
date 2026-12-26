#include "Editors/QuestsEditor/Editor.hpp"
#include "DebugLog.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"
#include "WindowsManager.hpp"

namespace QuestsEditor {

	Editor::Editor() {
		_margin = sf::Vector2i(32, 64);

		_title = std::make_unique<sf::Text>(basicFont, L"Quests Editor", 28);
		_title->setFillColor(basic_text_color);
		_title->setPosition(sf::Vector2f(32, 48));

	}

	Editor::~Editor() {

	}

	void Editor::create() {
		_main_menu = std::make_shared<MainMenu>();
		_list_panel = std::make_shared<QuestsListPanel>(_margin);
		_actions_panel = std::make_shared<ActionsPanel>(_margin);
		_name_panel = std::make_shared<NamePanel>(_margin);
		_quest_panel = std::make_shared<QuestPanel>(_margin);
		_step_edit_panel = std::make_shared<StepEditPanel>(_margin);
		_step_action_panel = std::make_shared<StepActionPanel>(_margin);
	}

	void Editor::cursorHover() {

		Main::Editor::cursorHover();

		if(Main::windows_manager->get_back())
			return;
		
		if (_main_menu->_state != Components::MainMenuStates::Closed) {
			_main_menu->cursorHover();
			return;
		}
		
		_list_panel->cursorHover();
		_actions_panel->cursorHover();
		_name_panel->cursorHover();
		_quest_panel->cursorHover();
		_step_edit_panel->cursorHover();
		_step_action_panel->cursorHover();
		_main_menu->cursorHover();
		

	}

	void Editor::handleEvent(const sf::Event& event) {

		if (Main::windows_manager->get_back())
			return;
		
		_main_menu->handleEvent(event);
		
		if (_main_menu->_state != Components::MainMenuStates::Closed) {
			return;
		}
		
		_list_panel->handleEvent(event);
		_actions_panel->handleEvent(event);
		_step_edit_panel->handleEvent(event);
		_step_action_panel->handleEvent(event);
		_name_panel->handleEvent(event);
		_quest_panel->handleEvent(event);
		

	}

	void Editor::update() {

		_list_panel->update();
		_actions_panel->update();
		_step_edit_panel->update();
		_step_action_panel->update();
		_name_panel->update();
		_quest_panel->update();
		_main_menu->update();
		

	}

	void Editor::draw() {

		Anubis::GUI_manager->setView();

		Anubis::render_window->draw(*_title);

		_quest_panel->draw();
		_name_panel->draw();
		_list_panel->draw();
		_actions_panel->draw();
		_step_edit_panel->draw();
		_step_action_panel->draw();
		_main_menu->draw();
		
	}

	std::shared_ptr<Editor> editor = nullptr;
}