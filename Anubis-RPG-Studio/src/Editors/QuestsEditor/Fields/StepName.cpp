#include "Editors/QuestsEditor/Fields/StepName.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Editors/QuestsEditor/QuestPanel.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	StepName::StepName() : Field() {
		
		setName(L"Step name");

		_input = std::make_shared<Controls::TextInput>(sf::Vector2i(320, 32), L"type here ..", 24, 17u);
		_input->setPosition(_rect.position + sf::Vector2i(_rect.size.x - _input->getSize().x - 8, _rect.size.y / 2 - _input->getSize().y / 2));

		_input->_onEditedFunction = [this]() {
			QuestsEditor::editor->_quest_panel->_selected->updateStatsAndRect();
			updateScrollbar();
		};
	}

	StepName::~StepName() {

	}

	void StepName::setPosition(sf::Vector2i position) {
		Field::setPosition(position);
		_input->setPosition(_rect.position + sf::Vector2i(_rect.size.x - _input->getSize().x - 8, _rect.size.y / 2 - _input->getSize().y / 2));
	}

	std::wstring StepName::getValue() {
		std::wstring text = _input->getText();
		if (text.empty()) text = L"without name";
		return text;
	}

	void StepName::cursorHover() {
		Field::cursorHover();
		_input->cursorHover();
	}

	void StepName::handleEvent(const sf::Event& event) {
		Field::handleEvent(event);
		_input->handleEvent(event);
	}

	void StepName::update() {
		Field::update();
		_input->update();
	}

	void StepName::draw() {
		Field::draw();

		_input->draw();
	}
}