#pragma once
#include "GUIManager.hpp"
#include "SFML/Graphics.hpp"
#include "Editors/QuestsEditor/Fields/Field.hpp"
#include "Controls/NumberInput.hpp"

namespace QuestsEditor {

	class NextStep : public Field {
	public:
		std::shared_ptr<Controls::NumberInput> _input;

		NextStep();
		~NextStep();

		virtual void setPosition(sf::Vector2i position);
		virtual std::wstring getValue();

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();

	};
}
