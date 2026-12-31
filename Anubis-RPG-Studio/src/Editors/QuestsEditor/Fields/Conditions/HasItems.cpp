#include "Editors/QuestsEditor/Fields/Conditions/HasItems.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Editors/QuestsEditor/QuestPanel.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	HasItems::HasItems() : Condition() {
		setName(L"Player has items");

		_item = std::make_shared<Controls::TextInput>(sf::Vector2i(192, 32), L"item name", 24, 17u);
		_count = std::make_shared<Controls::NumberInput>(sf::Vector2i(80, 32), L"count", 4, 17u);

		_item->_onEditedFunction = [this]() {
			QuestsEditor::editor->_quest_panel->_selected->updateStatsAndRect();
			updateScrollbar();
			setPosition(_rect.position);
			};

		_count->_onEditedFunction = [this]() {
			QuestsEditor::editor->_quest_panel->_selected->updateStatsAndRect();
			updateScrollbar();
			setPosition(_rect.position);
			};
	}

	HasItems::~HasItems() {

	}

	void HasItems::setPosition(sf::Vector2i position) {
		Condition::setPosition(position);
		_item->setPosition(_rect.position + sf::Vector2i(_rect.size.x - 80 - 8 - 192 - 8, (_rect.size.y - _item->getSize().y)/2));
		_count->setPosition(_rect.position + sf::Vector2i(_rect.size.x - 80 - 8, (_rect.size.y - _count->getSize().y) / 2));
	}

	std::wstring HasItems::getValue() {
		std::wstring itemName = _item->getText();
		if (itemName.empty()) itemName = L"item";
		return itemName + L" = " + std::to_wstring(_count->getNumber());
	}

	void HasItems::cursorHover() {
		if (Anubis::GUI_manager->Element_pressed == nullptr || Anubis::GUI_manager->Element_pressed == _item)
		_item->cursorHover();

		if (Anubis::GUI_manager->Element_pressed == nullptr || Anubis::GUI_manager->Element_pressed == _count)
		_count->cursorHover();
	}

	void HasItems::handleEvent(const sf::Event& event) {
		_item->handleEvent(event);
		_count->handleEvent(event);

	}

	void HasItems::update() {
		_item->update();
		_count->update();

	}

	void HasItems::draw() {
	
		Condition::draw();

		_item->draw();
		_count->draw();
	}
}