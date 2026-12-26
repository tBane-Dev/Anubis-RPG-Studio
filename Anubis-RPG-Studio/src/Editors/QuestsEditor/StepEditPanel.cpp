#include "Editors/QuestsEditor/StepEditPanel.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"
#include "DebugLog.hpp"

namespace QuestsEditor {
	
	StepEditPanel::StepEditPanel(sf::Vector2i margin) : Panel(sf::Vector2i(520, 900 - 192), sf::Vector2i(1332 + margin.x, QuestsEditor::editor->_main_menu->getSize().y + margin.y + 192)) {

		// title
		_title = std::make_unique<sf::Text>(basicFont, L"Step Edit", 20);
		_title->setFillColor(basic_text_color);
		_title->setPosition(sf::Vector2f(_rect.position.x + 16, _rect.position.y + 16));
	}

	StepEditPanel::~StepEditPanel() {

	}

	void StepEditPanel::cursorHover() {
		Components::Panel::cursorHover();
	
	}

	void StepEditPanel::handleEvent(const sf::Event& event) {
		Components::Panel::handleEvent(event);

	}

	void StepEditPanel::update() {
		Components::Panel::update();

	}

	void StepEditPanel::draw() {
		Components::Panel::draw();

		Anubis::render_window->draw(*_title);

	}
}