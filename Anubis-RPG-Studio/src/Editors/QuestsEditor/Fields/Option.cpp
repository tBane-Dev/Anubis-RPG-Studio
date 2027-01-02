#include "Editors/QuestsEditor/Fields/Option.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Editors/QuestsEditor/EditStepPanel.hpp"
#include "Theme.hpp"
#include "Cursor.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	Option::Option() : Field() {
		
		setName(L"Option");
		_checkbox = std::make_shared<Controls::Checkbox>(Anubis::textures_manager->getTexture(L"assets\\tex\\collapse.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\collapse_hover.png"));
		_checkbox->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\expand.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\expand_hover.png"));
		_checkbox->setValue(0);
		_checkbox->setPosition(_rect.position + sf::Vector2i(_rect.size.x - 48, 8));
		_conditions.clear();

		_checkbox->_onclick_func = [this]() { // update fields and scrollbar

			QuestsEditor::editor->_edit_step_panel->_scrollbar->setMax(QuestsEditor::editor->_edit_step_panel->getAllFieldsRect().y - QuestsEditor::editor->_edit_step_panel->_fieldsRect->size.y);
			QuestsEditor::editor->_edit_step_panel->_scrollbar->setValue(std::clamp(QuestsEditor::editor->_edit_step_panel->_scrollbar->_value, 0, QuestsEditor::editor->_edit_step_panel->_scrollbar->_max_value));

			sf::Vector2i position = QuestsEditor::editor->_edit_step_panel->_fieldsRect->position;

			for (auto& field : QuestsEditor::editor->_edit_step_panel->_step->_fields) {
				field->setPosition(position - sf::Vector2i(0, QuestsEditor::editor->_edit_step_panel->_scrollbar->getValue()));
				position += sf::Vector2i(0, field->getRect().size.y);
			}
		};

		_nextStep = std::make_shared<NextStep>();
	}

	Option::~Option() {

	}

	sf::IntRect Option::getRect() {


		sf::IntRect rect;
		rect.position = _rect.position;

		if (_checkbox->_value == 0) {
			rect.size = _rect.size;
		}
		else {
			rect.size = sf::Vector2i(_rect.size.x, 48);
		}

		return rect;
	}

	void Option::setSize(sf::Vector2i size) {
		Field::setSize(sf::Vector2i(size.x, ((int)_conditions.size() + 2) * 48));
		_nextStep->setSize(sf::Vector2i(size.x, 48));
	}

	void Option::addCondition(std::shared_ptr<Condition> condition) {
		_conditions.push_back(condition);
		condition->setPosition(_rect.position + sf::Vector2i(0, _rect.size.y - 48));
		_rect.size.y += 48;
		_nextStep->setPosition(_rect.position + sf::Vector2i(0, _rect.size.y - 48));
	}

	void Option::setPosition(sf::Vector2i position) {
		Field::setPosition(position);

		_checkbox->setPosition(_rect.position + sf::Vector2i(_rect.size.x - 48, 8));

		for (int i = 0; i < _conditions.size(); i += 1) {
			_conditions[i]->setPosition(_rect.position + sf::Vector2i(0, (i+1) * 48));
		}

		_nextStep->setPosition(_rect.position + sf::Vector2i(0, (_conditions.size() + 1) * 48));
	}

	void Option::cursorHover() {
		Field::cursorHover();

		_checkbox->cursorHover();
			
		if (_checkbox->_value == 0) {
			if (getRect().contains(Cursors::cursor->_position)) {
				for (auto& condition : _conditions) {
					condition->cursorHover();
				}
				_nextStep->cursorHover();
			}
		}
		
	}

	void Option::handleEvent(const sf::Event& event) {
		Field::handleEvent(event);
		
		_checkbox->handleEvent(event);

		if (_checkbox->_value == 0) {
			for (auto& condition : _conditions) {
				condition->handleEvent(event);
			}
			_nextStep->handleEvent(event);
		}

	}

	void Option::update() {
		Field::update();

		_checkbox->update();

		for (auto& condition : _conditions) {
			condition->update();
		}

		_nextStep->update();
	}

	void Option::draw() {
		Field::draw();

		_checkbox->draw();

		if (_checkbox->_value == 0) {
			for (auto& condition : _conditions) {
				condition->draw();
			}

			_nextStep->draw();
		}

		int border = 1;
		sf::RectangleShape rect(sf::Vector2f(sf::Vector2i(getRect().size.x - 2 * border, getRect().size.y - 2 * border)));
		rect.setPosition(sf::Vector2f(getRect().position + sf::Vector2i(border, border)));
		rect.setFillColor(sf::Color::Transparent);
		rect.setOutlineColor(sf::Color(15, 15, 15, 255));
		rect.setOutlineThickness(border);
		Anubis::render_window->draw(rect);

	}

}