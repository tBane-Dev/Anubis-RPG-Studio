#include "Editors/QuestsEditor/Fields/Field.hpp"
#include "Controls/Scrollbar.hpp"
#include "Editors/QuestsEditor/Editor.hpp" 
#include "Theme.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	Field::Field() : Element() {

		static int id = 0;

		_name = std::make_unique<sf::Text>(basicFont, L"label" + std::to_wstring(id++), 17u);
		_name->setFillColor(basic_text_color);
		_name->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(8, (_rect.size.y - basicFont.getLineSpacing(17u)) / 2)));

	}

	Field::~Field() {

	}

	sf::IntRect Field::getRect() {
		return _rect;
	}

	void Field::setSize(sf::Vector2i size) {
		_rect.size = size;
	}

	void Field::setName(std::wstring name) {
		_name->setString(name);
	}

	void Field::setPosition(sf::Vector2i position) {
		_rect.position = position;
		_name->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(8, (48 - basicFont.getLineSpacing(17u)) / 2)));
	}

	void Field::updateScrollbar() {

		std::shared_ptr<Controls::Scrollbar> scrollbar = QuestsEditor::editor->_edit_step_panel->_scrollbar;

		std::shared_ptr<sf::IntRect> fieldsRect = QuestsEditor::editor->_edit_step_panel->_fieldsRect;

		int y = _rect.position.y - fieldsRect->position.y + scrollbar->getValue();
		int minValue = std::max(0, y + _rect.size.y - fieldsRect->size.y);
		int maxValue = std::max(minValue, std::min(y, scrollbar->_max_value));

		scrollbar->setValue(std::clamp(scrollbar->getValue(), minValue, maxValue));
		scrollbar->_func();
	}

	std::wstring Field::getValue() {
		return L"";
	}

	void Field::cursorHover() {
	
	}

	void Field::handleEvent(const sf::Event& event) {

	}

	void Field::update() {

	}

	void Field::draw() {
		int border = 1;
		sf::RectangleShape rect(sf::Vector2f(sf::Vector2i(_rect.size.x - 2*border, 48 - 2*border)));
		rect.setPosition(sf::Vector2f(_rect.position + sf::Vector2i(border, border)));
		rect.setFillColor(sf::Color(55, 55, 55, 255));
		rect.setOutlineColor(sf::Color(15, 15, 15, 255));
		rect.setOutlineThickness(border);
		Anubis::render_window->draw(rect);

		Anubis::render_window->draw(*_name);
	}
}