#include "Editors/QuestsEditor/Fields/Conditions/IsOnPosition.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Editors/QuestsEditor/QuestPanel.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	IsOnPosition::IsOnPosition() : Condition() {
		setName(L"Player on position");

		_x = std::make_shared<Controls::NumberInput>(sf::Vector2i(80, 32), L"x", 9, 17u);
		_z = std::make_shared<Controls::NumberInput>(sf::Vector2i(80, 32), L"z", 9, 17u);
		_r = std::make_shared<Controls::NumberInput>(sf::Vector2i(80, 32), L"radius", 9, 17u);

		_x->_onEditedFunction = [this]() {
			QuestsEditor::editor->_quest_panel->_selected->updateStatsAndRect();
			updateScrollbar();
			setPosition(_rect.position);
			};

		_z->_onEditedFunction = [this]() {
			QuestsEditor::editor->_quest_panel->_selected->updateStatsAndRect();
			updateScrollbar();
			setPosition(_rect.position);
			};

		_r->_onEditedFunction = [this]() {
			QuestsEditor::editor->_quest_panel->_selected->updateStatsAndRect();
			updateScrollbar();
			setPosition(_rect.position);
			};
	}

	IsOnPosition::~IsOnPosition() {

	}

	void IsOnPosition::setPosition(sf::Vector2i position) {
		Condition::setPosition(position);
		_x->setPosition(_rect.position + sf::Vector2i(_rect.size.x - 80 - 8 - 80 - 8 - 80 - 8, (_rect.size.y - _x->getSize().y)/2));
		_z->setPosition(_rect.position + sf::Vector2i(_rect.size.x - 80 - 8 - 80 - 8, (_rect.size.y - _z->getSize().y) / 2));
		_r->setPosition(_rect.position + sf::Vector2i(_rect.size.x - 80 - 8, (_rect.size.y - _r->getSize().y) / 2));
	}

	std::wstring IsOnPosition::getValue() {
		return L"x=" + std::to_wstring(_x->getNumber()) + L" z=" + std::to_wstring(_z->getNumber()) + L" r=" + std::to_wstring(_r->getNumber());
	}

	void IsOnPosition::cursorHover() {

		if (Anubis::GUI_manager->Element_pressed == nullptr || Anubis::GUI_manager->Element_pressed == _x)
			_x->cursorHover();
		
		if (Anubis::GUI_manager->Element_pressed == nullptr || Anubis::GUI_manager->Element_pressed == _z)
			_z->cursorHover();
		
		if (Anubis::GUI_manager->Element_pressed == nullptr || Anubis::GUI_manager->Element_pressed == _r)
			_r->cursorHover();
	}

	void IsOnPosition::handleEvent(const sf::Event& event) {
		_x->handleEvent(event);
		_z->handleEvent(event);
		_r->handleEvent(event);
	}

	void IsOnPosition::update() {
		_x->update();
		_z->update();
		_r->update();
	}

	void IsOnPosition::draw() {
	
		Condition::draw();

		_x->draw();
		_z->draw();
		_r->draw();
	}
}