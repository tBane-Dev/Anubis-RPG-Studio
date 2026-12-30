#pragma once
#include "GUIManager.hpp"
#include "SFML/Graphics.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/Condition.hpp"
#include "Controls/TextInput.hpp"
#include "Controls/NumberInput.hpp"

namespace QuestsEditor {

	class HasLessItems : public Condition {
	public:

		std::shared_ptr<Controls::TextInput> _item;
		std::shared_ptr<Controls::NumberInput> _count;

		HasLessItems();
		~HasLessItems();

		virtual void setPosition(sf::Vector2i position);
		virtual std::wstring getValue();

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();

	};
}
