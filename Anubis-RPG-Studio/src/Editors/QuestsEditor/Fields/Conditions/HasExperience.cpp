#include "Editors/QuestsEditor/Fields/Conditions/HasExperience.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Editors/QuestsEditor/QuestPanel.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	HasExperience::HasExperience() : Condition() {
		setName(L"Player has experience");

		_count = std::make_shared<Controls::NumberInput>(sf::Vector2i(160, 32), L"count", 4, 17u);
		_count->_onEditedFunction = [this]() {
			QuestsEditor::editor->_quest_panel->_selected->updateStatsAndRect();
			updateScrollbar();
			setPosition(_rect.position);
			};
	}

	HasExperience::~HasExperience() {

	}

	void HasExperience::setPosition(sf::Vector2i position) {
		Condition::setPosition(position);
		_count->setPosition(_rect.position + sf::Vector2i(_rect.size.x - 160 - 8, (_rect.size.y - _count->getSize().y) / 2));
	}

	std::wstring HasExperience::getValue() {
		return std::to_wstring(_count->getNumber());
	}

	void HasExperience::cursorHover() {
		if(Anubis::GUI_manager->Element_pressed == nullptr || Anubis::GUI_manager->Element_pressed == _count)
			_count->cursorHover();
	}

	void HasExperience::handleEvent(const sf::Event& event) {
		_count->handleEvent(event);

	}

	void HasExperience::update() {
		_count->update();

	}

	void HasExperience::draw() {
	
		Condition::draw();

		_count->draw();
	}
}