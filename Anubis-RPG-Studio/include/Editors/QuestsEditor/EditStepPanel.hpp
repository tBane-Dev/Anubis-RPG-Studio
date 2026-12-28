#pragma once
#include "Components/Panel.hpp"
#include "SFML/Graphics.hpp"
#include "Editors/QuestsEditor/Fields/Field.hpp"
#include "Controls/Scrollbar.hpp"

namespace QuestsEditor {

	class EditStepPanel : public Components::Panel {
	public:

		std::unique_ptr<sf::Text> _title;
		sf::IntRect _fieldsRect;
		std::vector<std::shared_ptr<Field>> _fields;
		std::shared_ptr<Controls::Scrollbar> _scrollbar;

		EditStepPanel(sf::Vector2i margin);
		~EditStepPanel();

		void createFields();
		sf::Vector2i getAllFieldsRect();
		void createScrollbar();

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();

	};
}
