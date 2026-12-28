#include "Editors/QuestsEditor/ActionStepPanel.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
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

		};

		_remove->_onclick_func = [this]() {
			if (QuestsEditor::editor->_quest_panel->_selected) {
				std::erase_if(QuestsEditor::editor->_quest_panel->_steps, [](const std::shared_ptr<QuestStep>& step) {
					return step->_isSelected;
					});
				QuestsEditor::editor->_quest_panel->_selected = nullptr;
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