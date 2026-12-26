#include "Editors/QuestsEditor/EditStepPanel.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"
#include "DebugLog.hpp"

namespace QuestsEditor {
	
	EditStepPanel::EditStepPanel(sf::Vector2i margin) : Panel(sf::Vector2i(520, 900 - 192), sf::Vector2i(1332 + margin.x, QuestsEditor::editor->_main_menu->getSize().y + margin.y + 192)) {

		// title
		_title = std::make_unique<sf::Text>(basicFont, L"Step Edit", 20);
		_title->setFillColor(basic_text_color);
		_title->setPosition(sf::Vector2f(_rect.position.x + 16, _rect.position.y + 16));


		int m = 16;									// margin
		int mt = basicFont.getLineSpacing(20) + 8;	// margin top
		_fieldsRect.size = getSize() - sf::Vector2i(2 * m, 2 * m + mt);
		_fieldsRect.position = getPosition() + sf::Vector2i(m, m + mt);

		createFields();
	}

	EditStepPanel::~EditStepPanel() {

	}

	void EditStepPanel::createFields() {

		_fields.clear();
	}


	void EditStepPanel::cursorHover() {
		Components::Panel::cursorHover();
	
	}

	void EditStepPanel::handleEvent(const sf::Event& event) {
		Components::Panel::handleEvent(event);

	}

	void EditStepPanel::update() {
		Components::Panel::update();

	}

	void EditStepPanel::draw() {
		Components::Panel::draw();

		Anubis::render_window->draw(*_title);

		sf::RectangleShape rect(sf::Vector2f(_fieldsRect.size));
		rect.setPosition(sf::Vector2f(_fieldsRect.position));
		rect.setFillColor(sf::Color(47, 47, 47, 255));
		Anubis::render_window->draw(rect);
	}
}