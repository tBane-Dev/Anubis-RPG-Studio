#pragma once
#include "GUIManager.hpp"
#include "SFML/Graphics.hpp"
#include "Editors/QuestsEditor/Fields/Field.hpp"
#include "Controls/Checkbox.hpp" 
#include "Editors/QuestsEditor/Fields/Conditions/Condition.hpp"
#include "Editors/QuestsEditor/Fields/NextStep.hpp"


namespace QuestsEditor {

	class Option : public Field {
	public:
		std::shared_ptr<Controls::Checkbox> _checkbox;
		std::vector<std::shared_ptr<Condition>> _conditions;
		std::shared_ptr<NextStep> _nextStep;

		Option();
		~Option();

		virtual void setPosition(sf::Vector2i position);
		virtual sf::IntRect getRect();
		virtual void setSize(sf::Vector2i size);

		void addCondition(std::shared_ptr<Condition> condition);

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();

	};
}
