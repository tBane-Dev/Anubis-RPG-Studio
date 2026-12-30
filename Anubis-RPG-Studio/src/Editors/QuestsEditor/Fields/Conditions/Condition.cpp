#include "Editors/QuestsEditor/Fields/Conditions/Condition.hpp"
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