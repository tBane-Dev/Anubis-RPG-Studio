#pragma once
#include "GUIManager.hpp"
#include "SFML/Graphics.hpp"
#include "Editors/QuestsEditor/Fields/Field.hpp"

namespace QuestsEditor {

	class Condition : public Field {
	public:

		const static int padding = 8;

		Condition();
		~Condition();

		virtual void setPosition(sf::Vector2i position);
		virtual std::wstring getValue();
		virtual void updateScrollbar();

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();

	};
}
