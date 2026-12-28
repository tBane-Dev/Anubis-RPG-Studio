#pragma once
#include "Components/Panel.hpp"
#include "Controls/TextInput.hpp"
#include "Controls/ButtonWithTextAndSprite.hpp"
#include "3D/Model3D.hpp"

namespace QuestsEditor {
	class ActionStepPanel : public Components::Panel {
	public:

		std::unique_ptr<sf::Text> _title;
		
		std::shared_ptr<Controls::ButtonWithTextAndSprite> _add;
		std::shared_ptr<Controls::ButtonWithTextAndSprite> _remove;

		ActionStepPanel(sf::Vector2i margin);
		~ActionStepPanel();

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();

	};
}
