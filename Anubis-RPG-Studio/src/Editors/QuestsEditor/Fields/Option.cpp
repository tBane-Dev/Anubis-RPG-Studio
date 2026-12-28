#include "Editors/QuestsEditor/Fields/Option.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	Option::Option() : Field() {
		
		setName(L"Option");
		//_conditions.clear();
	}

	Option::~Option() {

	}

	void Option::setPosition(sf::Vector2i position) {
		Field::setPosition(position);
	}

	void Option::cursorHover() {
		Field::cursorHover();
	}

	void Option::handleEvent(const sf::Event& event) {
		Field::handleEvent(event);
	}

	void Option::update() {
		Field::update();
	}

	void Option::draw() {
		Field::draw();
	}
}