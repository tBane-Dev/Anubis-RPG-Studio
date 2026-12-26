#pragma once
#include "EditorsManager.hpp"
#include "Editors/QuestsEditor/MainMenu.hpp"
#include "Editors/QuestsEditor/QuestsListPanel.hpp"
#include "Editors/QuestsEditor/ActionsPanel.hpp"
#include "Editors/QuestsEditor/NamePanel.hpp"
#include "Editors/QuestsEditor/QuestPanel.hpp"
#include "Editors/QuestsEditor/StepEditPanel.hpp"
#include "Editors/QuestsEditor/StepActionPanel.hpp"


namespace QuestsEditor {

	class Editor : public Main::Editor {
	public:

		std::unique_ptr<sf::Text> _title;
		sf::Vector2i _margin;

		std::shared_ptr<MainMenu> _main_menu;
		std::shared_ptr<QuestsListPanel> _list_panel;
		std::shared_ptr<ActionsPanel> _actions_panel;
		std::shared_ptr<NamePanel> _name_panel;
		std::shared_ptr<StepActionPanel> _step_action_panel;
		std::shared_ptr<QuestPanel> _quest_panel;
		std::shared_ptr<StepEditPanel> _step_edit_panel;
		

		Editor();
		~Editor();

		void create();

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();

	};

	extern std::shared_ptr<Editor> editor;

}