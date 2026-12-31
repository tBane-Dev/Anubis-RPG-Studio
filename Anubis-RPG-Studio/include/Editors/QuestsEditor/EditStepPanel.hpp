#pragma once
#include "Components/Panel.hpp"
#include "SFML/Graphics.hpp"
#include "Editors/QuestsEditor/QuestPanel.hpp"
#include "Controls/Scrollbar.hpp"

namespace QuestsEditor {

	class EditStepPanel : public Components::Panel {
	public:

		std::unique_ptr<sf::Text> _title;
		std::shared_ptr<QuestStep> _step;
		std::shared_ptr<sf::IntRect> _fieldsRect;
		std::shared_ptr<Controls::Scrollbar> _scrollbar;

		EditStepPanel(sf::Vector2i margin);
		~EditStepPanel();

		sf::Vector2i getAllFieldsRect();
		void createScrollbar();

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();

	};
}
