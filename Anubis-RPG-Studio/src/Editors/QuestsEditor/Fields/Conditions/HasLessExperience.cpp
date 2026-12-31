#include "Editors/QuestsEditor/Fields/Conditions/HasLessExperience.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Editors/QuestsEditor/QuestPanel.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	HasLessExperience::HasLessExperience() : Condition() {
		setName(L"Player has less experience");

		_count = std::make_shared<Controls::NumberInput>(sf::Vector2i(160, 32), L"count", 4, 17u);

		_count->_onEditedFunction = [this]() {
			QuestsEditor::editor->_quest_panel->_selected->updateStatsAndRect();
			updateScrollbar();
			setPosition(_rect.position);
			};

	}

	HasLessExperience::~HasLessExperience() {

	}

	void HasLessExperience::setPosition(sf::Vector2i position) {
		Condition::setPosition(position);
		_count->setPosition(_rect.position + sf::Vector2i(_rect.size.x - 160 - 8, (_rect.size.y - _count->getSize().y) / 2));
	}

	std::wstring HasLessExperience::getValue() {
		return std::to_wstring(_count->getNumber());
	}

	void HasLessExperience::cursorHover() {

		if (Anubis::GUI_manager->Element_pressed == nullptr || Anubis::GUI_manager->Element_pressed == _count)
		_count->cursorHover();
	}

	void HasLessExperience::handleEvent(const sf::Event& event) {
		_count->handleEvent(event);

	}

	void HasLessExperience::update() {
		_count->update();

	}

	void HasLessExperience::draw() {
	
		Condition::draw();

		_count->draw();
	}
}