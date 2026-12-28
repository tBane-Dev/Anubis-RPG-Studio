#pragma once
#include "GUIManager.hpp"
#include "SFML/Graphics.hpp"
#include "Editors/QuestsEditor/Fields/Field.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/Condition.hpp"

namespace QuestsEditor {

	class Option : public Field {
	public:
		std::vector<std::shared_ptr<Condition>> _conditions;

		Option();
		~Option();

		virtual void setPosition(sf::Vector2i position);

		void addCondition(std::shared_ptr<Condition> condition);

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();

	};
}
