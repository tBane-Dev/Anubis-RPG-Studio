#pragma once
#include "Components/MainMenu/MainMenu.hpp"
#include "Controls/OptionWithIcon.hpp"
#include "Controls/OptionWithCheckbox.hpp"
namespace ModelsEditor {
	class MainMenu : public Components::MainMenu {
	public:

		std::shared_ptr<Components::MenuButton> _file;
		std::shared_ptr<Components::MenuButton> _render;
		std::shared_ptr<Components::MenuButton> _settings;

		std::shared_ptr<Controls::OptionWithIcon> _file_back_to_map_editor;
		std::shared_ptr<Controls::OptionWithIcon> _file_import;
		std::shared_ptr<Controls::OptionWithIcon> _file_export;
		std::shared_ptr<Controls::OptionWithIcon> _file_exit;

		std::shared_ptr<Controls::OptionWithCheckbox> _render_colliders;
		std::shared_ptr<Controls::OptionWithCheckbox> _render_skeleton;

		MainMenu();
		~MainMenu();

		void handleEvent(const sf::Event& event);
		void update();
	};
}