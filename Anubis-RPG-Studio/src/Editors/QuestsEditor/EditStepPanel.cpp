#include "Editors/QuestsEditor/EditStepPanel.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Theme.hpp"
#include "Cursor.hpp"
#include "RenderWindow.hpp"
#include "DebugLog.hpp"
#include "Editors/QuestsEditor/Fields/StepName.hpp"
#include "Editors/QuestsEditor/Fields/Option.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/Condition.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/IsOnPosition.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasExperience.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasLessExperience.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasMoreExperience.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasItems.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasLessItems.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasMoreItems.hpp"

namespace QuestsEditor {
	
	EditStepPanel::EditStepPanel(sf::Vector2i margin) : Panel(sf::Vector2i(520, 900 - 192), sf::Vector2i(1332 + margin.x, QuestsEditor::editor->_main_menu->getSize().y + margin.y + 192)) {

		// title
		_title = std::make_unique<sf::Text>(basicFont, L"Step Edit", 20);
		_title->setFillColor(basic_text_color);
		_title->setPosition(sf::Vector2f(_rect.position.x + 16, _rect.position.y + 16));
			
		int m = 16;									// margin
		int mt = basicFont.getLineSpacing(20) + 8;	// margin top
		_fieldsRect = std::make_shared<sf::IntRect>();
		_fieldsRect->size = getSize() - sf::Vector2i(2 * m, 2 * m + mt);
		_fieldsRect->position = getPosition() + sf::Vector2i(m, m + mt);

		_step = nullptr;

		createScrollbar();
	}

	EditStepPanel::~EditStepPanel() {
		
	}

	sf::Vector2i EditStepPanel::getAllFieldsRect() {
		if (!_step)
			return sf::Vector2i(0, 0);

		sf::Vector2i size = sf::Vector2i(_fieldsRect->size.x, 0);

		for (auto& field : _step->_fields) {
			size.y += field->getRect().size.y;
		}

		return size;
	}

	void EditStepPanel::createScrollbar() {
		int w = 32;
		int h = _fieldsRect->size.y;
		int x = _fieldsRect->position.x + _fieldsRect->size.x - w;
		int y = _fieldsRect->position.y;
		int min = 0;
		int max = getAllFieldsRect().y - _fieldsRect->size.y;
		int ss = _fieldsRect->size.y;

		_scrollbar = std::make_shared<Controls::Scrollbar>(x, y, w, h, min, max, ss, 0);
		_scrollbar->_func = [this]() {
			sf::Vector2i position = _fieldsRect->position;

			if (_step != nullptr) {
				for (auto& field : _step->_fields) {
					field->setPosition(position - sf::Vector2i(0, _scrollbar->getValue()));
					position += sf::Vector2i(0, field->getRect().size.y);
				}
			}
		};
		_scrollbar->setScrollArea(_fieldsRect, 16);
	}

	void EditStepPanel::cursorHover() {
		Components::Panel::cursorHover();
		_scrollbar->cursorHover();

		if (Anubis::GUI_manager->Element_pressed == nullptr) {
			if (_step != nullptr) {
				if (_fieldsRect->contains(Cursors::cursor->_position)) {
					for (auto& field : _step->_fields) {
						field->cursorHover();
					}
				}
			}
		}
	}

	void EditStepPanel::handleEvent(const sf::Event& event) {
		Components::Panel::handleEvent(event);
		_scrollbar->handleEvent(event);

		if (_step != nullptr) {
			for (auto& field : _step->_fields) {
				field->handleEvent(event);
			}

		}
	}

	void EditStepPanel::update() {
		Components::Panel::update();
		_scrollbar->update();

		if (_step != nullptr) {
			for (auto& field : _step->_fields) {
				field->update();
			}
		}
	}

	void EditStepPanel::draw() {
		Components::Panel::draw();

		Anubis::render_window->draw(*_title);

		sf::RectangleShape rect(sf::Vector2f(_fieldsRect->size));
		rect.setPosition(sf::Vector2f(_fieldsRect->position));
		rect.setFillColor(sf::Color(47, 47, 47, 255));
		Anubis::render_window->draw(rect);

		// fields
		sf::FloatRect viewRect = sf::FloatRect(*_fieldsRect);
		sf::View view(viewRect);

		sf::FloatRect vp(
			sf::Vector2f(
				viewRect.position.x / Anubis::GUI_manager->_view.getSize().x,
				viewRect.position.y / Anubis::GUI_manager->_view.getSize().y
			),

			sf::Vector2f(
				viewRect.size.x / Anubis::GUI_manager->_view.getSize().x,
				viewRect.size.y / Anubis::GUI_manager->_view.getSize().y
			)
		);

		view.setViewport(vp);
		Anubis::render_window->setView(view);

		if (_step != nullptr) {
			for (auto& field : _step->_fields) {
				field->draw();
			}
		}

		_scrollbar->draw();

		//
		Anubis::GUI_manager->setView();
	}
}