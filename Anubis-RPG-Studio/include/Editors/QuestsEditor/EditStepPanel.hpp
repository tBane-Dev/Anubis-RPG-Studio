#pragma once
#include "Components/Panel.hpp"
#include "SFML/Graphics.hpp"

namespace QuestsEditor {

	class Field;

	class EditStepPanel : public Components::Panel {
	public:

		std::unique_ptr<sf::Text> _title;
		sf::IntRect _fieldsRect;
		std::vector<std::shared_ptr<Field>> _fields;

		EditStepPanel(sf::Vector2i margin);
		~EditStepPanel();

		void createFields();

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();

	};
}
