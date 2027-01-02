#include "Editors/QuestsEditor/ActionStepPanel.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Editors/QuestsEditor/Fields/Field.hpp"
#include "Editors/QuestsEditor/Fields/StepName.hpp"
#include "Editors/QuestsEditor/Fields/Option.hpp"
#include "Editors/QuestsEditor/Fields/NextStep.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/Condition.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/IsOnPosition.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasItems.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasLessItems.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasMoreItems.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasExperience.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasLessExperience.hpp"
#include "Editors/QuestsEditor/Fields/Conditions/HasMoreExperience.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"
#include "DebugLog.hpp"

namespace QuestsEditor {

	ActionStepPanel::ActionStepPanel(sf::Vector2i margin) : Panel(sf::Vector2i(520, 192), sf::Vector2i(1332 + margin.x, QuestsEditor::editor->_main_menu->getSize().y + margin.y)) {

		_title = std::make_unique<sf::Text>(basicFont, L"Step Action", 20);
		_title->setFillColor(basic_text_color);
		_title->setPosition(sf::Vector2f(_rect.position.x + 16, _rect.position.y + 16));


		_add = std::make_shared<Controls::ButtonWithTextAndSprite>(
			L"Add",
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_inactive.png"),
			sf::Vector2i(getPosition().x + (getSize().x - 192) / 2 - 104, getPosition().y + (getSize().y - 64) / 2 + 16)
		);

		_remove = std::make_shared<Controls::ButtonWithTextAndSprite>(
			L"Remove",
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\selectedBottomButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\bottomButton_inactive.png"),
			sf::Vector2i(getPosition().x + (getSize().x - 192) / 2 + 104, getPosition().y + (getSize().y - 64) / 2 + 16)
		);

		_add->_onclick_func = [this]() {

			std::shared_ptr<QuestStep> quest_step = std::make_shared<QuestStep>(QuestsEditor::editor->_quest_panel->getNewStepID());
			quest_step->setPosition(QuestsEditor::editor->_quest_panel->getPosition() + (QuestsEditor::editor->_quest_panel->getSize() - quest_step->_rect.size) / 2);
			QuestsEditor::editor->_quest_panel->unselect();
			QuestsEditor::editor->_quest_panel->select(quest_step);
			QuestsEditor::editor->_quest_panel->_steps.push_back(quest_step);


			sf::Vector2i position = QuestsEditor::editor->_edit_step_panel->_fieldsRect->position;
			sf::Vector2i size = sf::Vector2i(QuestsEditor::editor->_edit_step_panel->_fieldsRect->size.x - 32, 48);

			// step name field

			std::shared_ptr<QuestsEditor::StepName> field = std::make_shared<QuestsEditor::StepName>();
			field->setSize(size);
			field->setPosition(position);

			position += sf::Vector2i(0, field->getRect().size.y);
			quest_step->_fields.push_back(field);

			// TO-DO - to remove
			if (QuestsEditor::editor->_quest_panel->_steps.size() == 1) {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(quest_step->_fields.size()));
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

				std::shared_ptr<QuestsEditor::Condition> c8 = std::make_shared<IsOnPosition>();
				c8->setSize(size);
				field->addCondition(c8);

				std::shared_ptr<QuestsEditor::Condition> c9 = std::make_shared<HasItems>();
				c9->setSize(size);
				field->addCondition(c9);

				std::shared_ptr<QuestsEditor::Condition> c10 = std::make_shared<HasLessItems>();
				c10->setSize(size);
				field->addCondition(c10);

				std::shared_ptr<QuestsEditor::Condition> c11 = std::make_shared<HasMoreItems>();
				c11->setSize(size);
				field->addCondition(c11);

				std::shared_ptr<QuestsEditor::Condition> c12 = std::make_shared<HasExperience>();
				c12->setSize(size);
				field->addCondition(c12);

				std::shared_ptr<QuestsEditor::Condition> c13 = std::make_shared<HasLessExperience>();
				c13->setSize(size);
				field->addCondition(c13);

				std::shared_ptr<QuestsEditor::Condition> c14 = std::make_shared<HasMoreExperience>();
				c14->setSize(size);
				field->addCondition(c14);

				position += sf::Vector2i(0, field->getRect().size.y);
				quest_step->_fields.push_back(field);
			}

			// TO-DO - to remove
			else if (QuestsEditor::editor->_quest_panel->_steps.size() == 2) {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(quest_step->_fields.size()));
				field->setPosition(position);

				std::shared_ptr<QuestsEditor::Condition> c1 = std::make_shared<IsOnPosition>();
				c1->setSize(size);
				field->addCondition(c1);

				std::shared_ptr<QuestsEditor::Condition> c2 = std::make_shared<HasExperience>();
				c2->setSize(size);
				field->addCondition(c2);

				position += sf::Vector2i(0, field->getRect().size.y);
				quest_step->_fields.push_back(field);
			}

			// TO-DO - to remove
			else if (QuestsEditor::editor->_quest_panel->_steps.size() == 3) {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(quest_step->_fields.size()));
				field->setPosition(position);

				std::shared_ptr<QuestsEditor::Condition> c1 = std::make_shared<HasItems>();
				c1->setSize(size);
				field->addCondition(c1);

				position += sf::Vector2i(0, field->getRect().size.y);
				quest_step->_fields.push_back(field);
			}

			// TO-DO - to remove
			else if (QuestsEditor::editor->_quest_panel->_steps.size() == 4) {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(quest_step->_fields.size()));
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
				quest_step->_fields.push_back(field);

			}

			// TO-DO - to remove
			else if (QuestsEditor::editor->_quest_panel->_steps.size() == 5) {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(quest_step->_fields.size()));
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
				quest_step->_fields.push_back(field);

			}
			else {
				std::shared_ptr<QuestsEditor::Option> field = std::make_shared<QuestsEditor::Option>();
				field->setSize(size);
				field->setName(L"Option #" + std::to_wstring(quest_step->_fields.size()));
				field->setPosition(position);

				position += sf::Vector2i(0, field->getRect().size.y);
				quest_step->_fields.push_back(field);
			}

			quest_step->updateStatsAndRect();
			QuestsEditor::editor->_edit_step_panel->createScrollbar();
		};

		_remove->_onclick_func = [this]() {
			if (QuestsEditor::editor->_quest_panel->_selected) {
				std::erase_if(QuestsEditor::editor->_quest_panel->_steps, [](const std::shared_ptr<QuestStep>& step) {
					return step->_isSelected;
					});
				QuestsEditor::editor->_quest_panel->unselect();
			}
		};
	}

	ActionStepPanel::~ActionStepPanel() {

	}

	void ActionStepPanel::cursorHover() {
		Components::Panel::cursorHover(); 

		_add->cursorHover();
		_remove->cursorHover();
	}

	void ActionStepPanel::handleEvent(const sf::Event& event) {
		Components::Panel::handleEvent(event);

		_add->handleEvent(event);
		_remove->handleEvent(event);
	}

	void ActionStepPanel::update() {

		if (!editor)
			return;

		Components::Panel::update();

		_add->update();
		_remove->update();

	}

	void ActionStepPanel::draw() {
		Components::Panel::draw();

		Anubis::render_window->draw(*_title);

		_add->draw();
		_remove->draw();

	}
}