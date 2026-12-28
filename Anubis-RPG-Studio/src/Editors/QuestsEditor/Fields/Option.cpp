#include "Editors/QuestsEditor/Fields/Option.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/IsOnPosition.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"

namespace QuestsEditor {
	
	Option::Option() : Field() {
		
		setName(L"Option");
		_conditions.clear();
	}

	Option::~Option() {

	}

	void Option::addCondition(std::shared_ptr<Condition> condition) {
		_conditions.push_back(condition);
		condition->setPosition(_rect.position + sf::Vector2i(0, _rect.size.y));
		_rect.size.y += 48;
	}

	void Option::setPosition(sf::Vector2i position) {
		Field::setPosition(position);

		for (int i = 0; i < _conditions.size(); i += 1) {
			_conditions[i]->setPosition(_rect.position + sf::Vector2i(0, (i+1) * 48));
		}
	}

	void Option::cursorHover() {
		Field::cursorHover();

		for (auto& condition : _conditions) {
			condition->cursorHover();
		}
	}

	void Option::handleEvent(const sf::Event& event) {
		Field::handleEvent(event);

		for (auto& condition : _conditions) {
			condition->handleEvent(event);
		}
	}

	void Option::update() {
		Field::update();

		for (auto& condition : _conditions) {
			condition->update();
		}
	}

	void Option::draw() {
		Field::draw();

		for (auto& condition : _conditions) {
			condition->draw();
		}

		int border = 1;
		sf::RectangleShape rect(sf::Vector2f(sf::Vector2i(_rect.size.x - 2 * border, _rect.size.y - 2 * border)));
		rect.setPosition(sf::Vector2f(_rect.position + sf::Vector2i(border, border)));
		rect.setFillColor(sf::Color::Transparent);
		rect.setOutlineColor(sf::Color(15, 15, 15, 255));
		rect.setOutlineThickness(border);
		Anubis::render_window->draw(rect);

	}

}