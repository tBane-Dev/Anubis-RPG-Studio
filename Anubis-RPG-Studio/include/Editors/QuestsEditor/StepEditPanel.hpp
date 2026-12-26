#pragma once
#include "Components/Panel.hpp"

namespace QuestsEditor {


	class StepEditPanel : public Components::Panel {
	public:

		std::unique_ptr<sf::Text> _title;

		StepEditPanel(sf::Vector2i margin);
		~StepEditPanel();

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();

	};
}
