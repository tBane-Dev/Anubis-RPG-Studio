#include "Editors/QuestsEditor/Fields/Field.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	Field::Field() : Element() {
		_backgroundColor = sf::Color(63, 63, 63, 255);

		static int id = 0;

		_name = std::make_unique<sf::Text>(basicFont, L"label" + std::to_wstring(id++), 17u);
		_name->setFillColor(basic_text_color);
		_name->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(8, (_rect.size.y - basicFont.getLineSpacing(17u)) / 2)));

	}

	Field::~Field() {

	}

	void Field::setBackgroundColor(sf::Color color) {
		_backgroundColor = color;
	}

	sf::IntRect Field::getRect() {
		return _rect;
	}

	void Field::setSize(sf::Vector2i size) {
		_rect.size = size;
	}

	void Field::setPosition(sf::Vector2i position) {
		_rect.position = position;
		_name->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(8, (_rect.size.y - basicFont.getLineSpacing(17u)) / 2)));
	}

	void Field::setName(std::wstring name) {
		_name->setString(name);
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
		rect.setFillColor(_backgroundColor);
		rect.setOutlineColor(sf::Color(15, 15, 15, 255));
		rect.setOutlineThickness(border);
		Anubis::render_window->draw(rect);

		Anubis::render_window->draw(*_name);
	}
}