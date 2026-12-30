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
		sf::Vector2i size = sf::Vector2i(_fieldsRect.size.x - 32, 48);

		for (int i = 0; i < 10; i += 1) {

			// step name field
			if (i == 0) {

				std::shared_ptr<QuestsEditor::StepName> field = std::make_shared<QuestsEditor::StepName>();
				field->setSize(size);
				field->setPosition(position);

				position += sf::Vector2i(0, field->getRect().size.y);
				_fields.push_back(field);

				continue;
			}

			// TO-DO - to remove
			if (i == 1) {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(i));
				field->setPosition(position);

				std::shared_ptr<QuestsEditor::Condition> c1 = std::make_shared<IsOnPosition>();
				c1->setSize(size);
				field->addCondition(c1);

				std::shared_ptr<QuestsEditor::Condition> c2 = std::make_shared<HasItems>();
				c2->setSize(size);
				field->addCondition(c2);

				std::shared_ptr<QuestsEditor::Condition> c3 = std::make_shared<HasLessItems>();
				c3->setSize(size);
				field->addCondition(c3);

				std::shared_ptr<QuestsEditor::Condition> c4 = std::make_shared<HasMoreItems>();
				c4->setSize(size);
				field->addCondition(c4);

				std::shared_ptr<QuestsEditor::Condition> c5 = std::make_shared<HasExperience>();
				c5->setSize(size);
				field->addCondition(c5);

				std::shared_ptr<QuestsEditor::Condition> c6 = std::make_shared<HasLessExperience>();
				c6->setSize(size);
				field->addCondition(c6);

				std::shared_ptr<QuestsEditor::Condition> c7 = std::make_shared<HasMoreExperience>();
				c7->setSize(size);
				field->addCondition(c7);

				position += sf::Vector2i(0, field->getRect().size.y);
				_fields.push_back(field);
				
				continue;
			}

			// TO-DO - to remove
			if (i == 2) {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(i));
				field->setPosition(position);

				std::shared_ptr<QuestsEditor::Condition> c1 = std::make_shared<IsOnPosition>();
				c1->setSize(size);
				field->addCondition(c1);

				position += sf::Vector2i(0, field->getRect().size.y);
				_fields.push_back(field);

				continue;
			}

			// TO-DO - to remove
			if (i == 3) {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(i));
				field->setPosition(position);

				std::shared_ptr<QuestsEditor::Condition> c1 = std::make_shared<HasItems>();
				c1->setSize(size);
				field->addCondition(c1);

				position += sf::Vector2i(0, field->getRect().size.y);
				_fields.push_back(field);

				continue;
			}
			
			// TO-DO - to remove
			if (i == 4) {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(i));
				field->setPosition(position);

				std::shared_ptr<QuestsEditor::Condition> c1 = std::make_shared<IsOnPosition>();
				c1->setSize(size);
				field->addCondition(c1);

				std::shared_ptr<QuestsEditor::Condition> c2 = std::make_shared<HasItems>();
				c2->setSize(size);
				field->addCondition(c2);

				std::shared_ptr<QuestsEditor::Condition> c3 = std::make_shared<HasLessItems>();
				c3->setSize(size);
				field->addCondition(c3);

				std::shared_ptr<QuestsEditor::Condition> c4 = std::make_shared<HasMoreItems>();
				c4->setSize(size);
				field->addCondition(c4);

				std::shared_ptr<QuestsEditor::Condition> c5 = std::make_shared<HasExperience>();
				c5->setSize(size);
				field->addCondition(c5);

				std::shared_ptr<QuestsEditor::Condition> c6 = std::make_shared<HasLessExperience>();
				c6->setSize(size);
				field->addCondition(c6);

				std::shared_ptr<QuestsEditor::Condition> c7 = std::make_shared<HasMoreExperience>();
				c7->setSize(size);
				field->addCondition(c7);

				position += sf::Vector2i(0, field->getRect().size.y);
				_fields.push_back(field);

				continue;
			}

			// TO-DO - to remove
			if (i == 5) {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(i));
				field->setPosition(position);

				std::shared_ptr<QuestsEditor::Condition> c1 = std::make_shared<IsOnPosition>();
				c1->setSize(size);
				field->addCondition(c1);

				std::shared_ptr<QuestsEditor::Condition> c2 = std::make_shared<HasItems>();
				c2->setSize(size);
				field->addCondition(c2);

				std::shared_ptr<QuestsEditor::Condition> c3 = std::make_shared<HasLessItems>();
				c3->setSize(size);
				field->addCondition(c3);

				std::shared_ptr<QuestsEditor::Condition> c4 = std::make_shared<HasMoreItems>();
				c4->setSize(size);
				field->addCondition(c4);

				std::shared_ptr<QuestsEditor::Condition> c5 = std::make_shared<HasExperience>();
				c5->setSize(size);
				field->addCondition(c5);

				std::shared_ptr<QuestsEditor::Condition> c6 = std::make_shared<HasLessExperience>();
				c6->setSize(size);
				field->addCondition(c6);

				std::shared_ptr<QuestsEditor::Condition> c7 = std::make_shared<HasMoreExperience>();
				c7->setSize(size);
				field->addCondition(c7);

				position += sf::Vector2i(0, field->getRect().size.y);
				_fields.push_back(field);

				continue;
			}

			// TO-DO - to removecro
			std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
			field->setSize(size);
			field->setName(L"Option #" + std::to_wstring(i));
			field->setPosition(position);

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

		if (_fieldsRect.contains(Cursors::cursor->_position)) {
			for (auto& field : _fields) {
				field->cursorHover();
			}
		}
	}

	void EditStepPanel::handleEvent(const sf::Event& event) {
		Components::Panel::handleEvent(event);
		_scrollbar->handleEvent(event);

		if (_fieldsRect.contains(Cursors::cursor->_position)) {
			for (auto& field : _fields) {
				field->handleEvent(event);
			}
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