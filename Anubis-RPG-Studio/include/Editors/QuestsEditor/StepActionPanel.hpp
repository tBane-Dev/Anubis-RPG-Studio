#pragma once
#include "Components/Panel.hpp"
#include "Controls/TextInput.hpp"
#include "Controls/ButtonWithTextAndSprite.hpp"
#include "3D/Model3D.hpp"

namespace QuestsEditor {
	class StepActionPanel : public Components::Panel {
	public:

		std::unique_ptr<sf::Text> _title;
		
		std::shared_ptr<ButtonWithTextAndSprite> _add;
		std::shared_ptr<ButtonWithTextAndSprite> _remove;

		StepActionPanel(sf::Vector2i margin);
		~StepActionPanel();

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();

	};
}
