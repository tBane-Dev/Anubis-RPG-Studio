#pragma once
#include "Components/MainMenu/MainMenu.hpp"
#include "Controls/OptionWithIcon.hpp"
#include "Controls/OptionWithCheckbox.hpp"

namespace QuestsEditor {
	class MainMenu : public Components::MainMenu {
	public:

		std::shared_ptr<Components::MenuButton> _file;
		std::shared_ptr<Components::MenuButton> _render;
		std::shared_ptr<Components::MenuButton> _settings;

		// FILE
		std::shared_ptr<Controls::OptionWithIcon> _file_back_to_map_editor;
		std::shared_ptr<Controls::OptionWithIcon> _file_import;
		std::shared_ptr<Controls::OptionWithIcon> _file_export;
		std::shared_ptr<Controls::OptionWithIcon> _file_exit;

		MainMenu();
		~MainMenu();

		virtual void handleEvent(const sf::Event& event);
		virtual void update();
	};
}