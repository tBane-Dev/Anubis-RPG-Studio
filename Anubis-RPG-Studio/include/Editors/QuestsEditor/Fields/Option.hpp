#pragma once
#include "GUIManager.hpp"
#include "SFML/Graphics.hpp"
#include "Editors/QuestsEditor/Fields/Field.hpp"

namespace QuestsEditor {

	class Option : public Field {
	public:
		//std::vector<std::shared_ptr<Confition>> _conditions;

		Option();
		~Option();

		virtual void setPosition(sf::Vector2i position);

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();

	};
}
