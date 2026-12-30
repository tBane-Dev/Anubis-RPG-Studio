#pragma once
#include "GUIManager.hpp"
#include "SFML/Graphics.hpp"
#include "Editors/QuestsEditor/Fields/Field.hpp"
#include "Controls/TextInput.hpp"

namespace QuestsEditor {

	class StepName : public Field {
	public:
		std::shared_ptr<Controls::TextInput> _input;

		StepName();
		~StepName();

		virtual void setPosition(sf::Vector2i position);
		virtual std::wstring getValue();

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();

	};
}
