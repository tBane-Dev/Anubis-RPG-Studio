#include "Editors/QuestsEditor/Fields/Conditions/Condition.hpp"
#include "Controls/Scrollbar.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"


namespace QuestsEditor {
	
	Condition::Condition() : Field() {

	}

	Condition::~Condition() {

	}

	void Condition::setPosition(sf::Vector2i position) {
		_rect.position = position;
		_name->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(8 + padding, (48 - basicFont.getLineSpacing(17u)) / 2)));
	}

	std::wstring Condition::getValue() {
		return L"";
	}

	void Condition::updateScrollbar() {

		std::shared_ptr<Controls::Scrollbar> scrollbar = QuestsEditor::editor->_edit_step_panel->_scrollbar;

		std::shared_ptr<sf::IntRect> fieldsRect = QuestsEditor::editor->_edit_step_panel->_fieldsRect;

		int y = _rect.position.y - fieldsRect->position.y + scrollbar->getValue();
		int minValue = std::max(0, y + _rect.size.y - fieldsRect->size.y);
		int maxValue = std::max(minValue, std::min(y, scrollbar->_max_value));

		scrollbar->setValue(std::clamp(scrollbar->getValue(), minValue, maxValue));
		scrollbar->_func();
	}

	void Condition::cursorHover() {
	
	}

	void Condition::handleEvent(const sf::Event& event) {

	}

	void Condition::update() {

	}

	void Condition::draw() {
		sf::RectangleShape rect(sf::Vector2f(sf::Vector2i(_rect.size)));
		rect.setPosition(sf::Vector2f(_rect.position));
		rect.setFillColor(sf::Color(39, 39, 39, 255));
		Anubis::render_window->draw(rect);

		Anubis::render_window->draw(*_name);
	}
}