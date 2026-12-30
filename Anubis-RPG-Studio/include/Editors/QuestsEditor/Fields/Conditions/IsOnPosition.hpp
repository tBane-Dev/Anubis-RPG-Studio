#pragma once
#include "GUIManager.hpp"
#include "SFML/Graphics.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/Condition.hpp"
#include "Controls/NumberInput.hpp"

namespace QuestsEditor {

	class IsOnPosition : public Condition {
	public:

		std::shared_ptr<Controls::NumberInput> _x;
		std::shared_ptr<Controls::NumberInput> _z;
		std::shared_ptr<Controls::NumberInput> _r;

		IsOnPosition();
		~IsOnPosition();

		virtual void setPosition(sf::Vector2i position);
		virtual std::wstring getValue();

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();

	};
}
