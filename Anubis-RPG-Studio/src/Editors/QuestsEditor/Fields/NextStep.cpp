#include "Editors/QuestsEditor/Fields/NextStep.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Editors/QuestsEditor/QuestPanel.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	NextStep::NextStep() : Field() {
		
		setName(L"Next step ID");
		int padding = 8;
		_name->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(8 + padding, (48 - basicFont.getLineSpacing(17u)) / 2)));

		_input = std::make_shared<Controls::NumberInput>(sf::Vector2i(160, 32), L"ID", 24, 17u);
		_input->setPosition(_rect.position + sf::Vector2i(_rect.size.x - _input->getSize().x - 8, _rect.size.y / 2 - _input->getSize().y / 2));
		_input->setValidatedText(L"-1");
		_input->_onEditedFunction = [this]() {
			QuestsEditor::editor->_quest_panel->_selected->updateStatsAndRect();
			updateScrollbar();
		};
	}

	NextStep::~NextStep() {

	}

	void NextStep::setPosition(sf::Vector2i position) {
		Field::setPosition(position);
		int padding = 8;
		_name->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(8 + padding, (48 - basicFont.getLineSpacing(17u)) / 2)));
		_input->setPosition(_rect.position + sf::Vector2i(_rect.size.x - _input->getSize().x - 8, _rect.size.y / 2 - _input->getSize().y / 2));
	}

	std::wstring NextStep::getValue() {
		std::wstring text = std::to_wstring(_input->getNumber());
		if (text.empty()) text = L"-1";
		return text;
	}

	void NextStep::cursorHover() {
		Field::cursorHover();
		_input->cursorHover();
	}

	void NextStep::handleEvent(const sf::Event& event) {
		Field::handleEvent(event);
		_input->handleEvent(event);
	}

	void NextStep::update() {
		Field::update();
		_input->update();
	}

	void NextStep::draw() {
		sf::RectangleShape rect(sf::Vector2f(sf::Vector2i(_rect.size)));
		rect.setPosition(sf::Vector2f(_rect.position));
		rect.setFillColor(sf::Color(39, 39, 39, 255));
		Anubis::render_window->draw(rect);

		Anubis::render_window->draw(*_name);

		_input->draw();
	}
}