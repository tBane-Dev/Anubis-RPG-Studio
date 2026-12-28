#include "Editors/QuestsEditor/EditStepPanel.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"
#include "DebugLog.hpp"
#include "Editors/QuestsEditor/Fields/StepName.hpp"
#include "Editors/QuestsEditor/Fields/Option.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/Condition.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/IsOnPosition.hpp"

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
		createScrollbar();
	}

	EditStepPanel::~EditStepPanel() {
		_fields.clear();
	}

	void EditStepPanel::createFields() {

		_fields.clear();

		sf::Vector2i position = _fieldsRect.position;
		sf::Color color1 = sf::Color(55, 55, 55, 255);
		sf::Color color2 = sf::Color(39, 39, 39, 255);

		for (int i = 0; i < 16; i += 1) {

			// step name field
			if (i == 0) {

				std::shared_ptr<QuestsEditor::StepName> field = std::make_shared<QuestsEditor::StepName>();
				field->setSize(sf::Vector2i(_fieldsRect.size.x - 32, 48)); // scrollbar has 32 px
				field->setPosition(position);
				field->setBackgroundColor(i % 2 == 0 ? color1 : color2);
				position += sf::Vector2i(0, field->getRect().size.y);
				_fields.push_back(field);

				continue;
			}

			std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
			field->setSize(sf::Vector2i(_fieldsRect.size.x - 32, 48)); // scrollbar has 32 px
			field->setName(L"Option #" + std::to_wstring(i));
			field->setPosition(position);
			field->setBackgroundColor(i % 2 == 0 ? color1 : color2);

			std::shared_ptr<QuestsEditor::Condition> c1 = std::make_shared<IsOnPosition>();
			c1->setSize(sf::Vector2i(_fieldsRect.size.x - 32, 48)); // scrollbar has 32 px
			field->addCondition(c1);
			
			std::shared_ptr<QuestsEditor::Condition> c2 = std::make_shared<IsOnPosition>();
			c2->setSize(sf::Vector2i(_fieldsRect.size.x - 32, 48)); // scrollbar has 32 px
			field->addCondition(c2);

			position += sf::Vector2i(0, field->getRect().size.y);
			_fields.push_back(field);
			return;
		}
	}

	sf::Vector2i EditStepPanel::getAllFieldsRect() {

		sf::Vector2i size = sf::Vector2i(_fieldsRect.size.x, 0);

		for (auto& field : _fields) {
			size.y += field->getRect().size.y;
		}

		return size;
	}

	void EditStepPanel::createScrollbar() {
		int w = 32;
		int h = _fieldsRect.size.y;
		int x = _fieldsRect.position.x + _fieldsRect.size.x - w;
		int y = _fieldsRect.position.y;
		int min = 0;
		int max = getAllFieldsRect().y - _fieldsRect.size.y;
		int ss = _fieldsRect.size.y;

		_scrollbar = std::make_shared<Controls::Scrollbar>(x, y, w, h, min, max, ss, 0);
		_scrollbar->_func = [this]() {
			sf::Vector2i position = _fieldsRect.position;

			for (auto& field : _fields) {
				field->setPosition(position - sf::Vector2i(0, _scrollbar->getValue()));
				position += sf::Vector2i(0, field->getRect().size.y);
			}
		};
	}

	void EditStepPanel::cursorHover() {
		Components::Panel::cursorHover();
		_scrollbar->cursorHover();

		for (auto& field : _fields) {
			field->cursorHover();
		}
	}

	void EditStepPanel::handleEvent(const sf::Event& event) {
		Components::Panel::handleEvent(event);
		_scrollbar->handleEvent(event);

		for (auto& field : _fields) {
			field->handleEvent(event);
		}

	}

	void EditStepPanel::update() {
		Components::Panel::update();
		_scrollbar->update();

		for (auto& field : _fields) {
			field->update();
		}
	}

	void EditStepPanel::draw() {
		Components::Panel::draw();

		Anubis::render_window->draw(*_title);

		sf::RectangleShape rect(sf::Vector2f(_fieldsRect.size));
		rect.setPosition(sf::Vector2f(_fieldsRect.position));
		rect.setFillColor(sf::Color(47, 47, 47, 255));
		Anubis::render_window->draw(rect);

		// fields
		sf::FloatRect viewRect = sf::FloatRect(_fieldsRect);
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

		for (auto& field : _fields) {
			field->draw();
		}

		_scrollbar->draw();

		//
		Anubis::GUI_manager->setView();
	}
}