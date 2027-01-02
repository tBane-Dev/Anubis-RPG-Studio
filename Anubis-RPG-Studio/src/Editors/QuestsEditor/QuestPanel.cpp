#include "Editors/QuestsEditor/QuestPanel.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Editors/QuestsEditor/Fields/Option.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"
#include "ShadersManager.hpp"
#include "Cursor.hpp"

namespace QuestsEditor {

	QuestStep::QuestStep(int id) {
		_rect = sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(256, 256));
		
		_isSelected = false;

		_isDragging = false;
		_offset = sf::Vector2i(0, 0);

		setID(id);
	}
	
	QuestStep::~QuestStep() {

	}

	void QuestStep::setPosition(sf::Vector2i position) {
		_rect.position = position;

		_textID->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(8, 4)));
	}

	void QuestStep::setID(int id) {
		_id = id;

		_textID = std::make_unique<sf::Text>(basicFont, L"ID: " + std::to_wstring(_id), 17u);
		_textID->setFillColor(basic_text_color);
	}

	void QuestStep::updateStatsAndRect() {
		_texts.clear();
		_values.clear();

		int textSize = 10;
		int padding = 8;
		int topPadding = padding + 4;
		int lineHeight = 14;

		for (auto& field : _fields) {
			std::shared_ptr<sf::Text> text = std::make_shared<sf::Text>(basicFont, field->_name->getString(), textSize);
			_texts.push_back(text);
			text->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(padding, topPadding + lineHeight * _texts.size())));

			std::shared_ptr<sf::Text> value = std::make_shared<sf::Text>(basicFont, field->getValue(), textSize);
			_values.push_back(value);

			value->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(_rect.size.x - value->getGlobalBounds().size.x - padding, topPadding + lineHeight * _values.size())));


			std::shared_ptr<Option> option = std::dynamic_pointer_cast<Option>(field);
			if (option) {
				for (auto& condition : option->_conditions) {
					std::shared_ptr<sf::Text> text = std::make_shared<sf::Text>(basicFont, condition->_name->getString(), textSize);
					_texts.push_back(text);
					text->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(2 * padding, topPadding + lineHeight * _texts.size())));

					std::shared_ptr<sf::Text> value = std::make_shared<sf::Text>(basicFont, condition->getValue(), textSize);
					_values.push_back(value);
					value->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(_rect.size.x - value->getGlobalBounds().size.x - padding, topPadding + lineHeight * _values.size())));
				}

				std::shared_ptr<sf::Text> text = std::make_shared<sf::Text>(basicFont, option->_nextStep->_name->getString(), textSize);
				_texts.push_back(text);
				text->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(2 * padding, topPadding + lineHeight * _texts.size())));

				std::shared_ptr<sf::Text> value = std::make_shared<sf::Text>(basicFont, option->_nextStep->getValue(), textSize);
				_values.push_back(value);
				value->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(_rect.size.x - value->getGlobalBounds().size.x - padding, topPadding + lineHeight * _values.size())));
			}
		}

		_rect.size.y = 20 + lineHeight * _texts.size() + topPadding + padding; // 20 for ID_text
	}

	void QuestStep::cursorHover() {
		if (_rect.contains(Cursors::cursor->_position)) {
			Anubis::GUI_manager->Element_hovered = shared_from_this();
		}
	}

	void QuestStep::handleEvent(const sf::Event& event) {

		if (const auto* mp = event.getIf<sf::Event::MouseButtonPressed>(); mp && mp->button == sf::Mouse::Button::Left) {
			std::shared_ptr<QuestStep> selected = QuestsEditor::editor->_quest_panel->_selected;
			bool editedNextStepID = false;

			if (selected) {
				for (auto& field : selected->_fields) {
					std::shared_ptr<Option> option = std::dynamic_pointer_cast<Option>(field);
					if (option && option->_nextStep->_input->_editState != Controls::NumberInputEditState::None) {
						editedNextStepID = true;

						if (selected.get() != this && _rect.contains(Cursors::cursor->_position)) {
							option->_nextStep->_input->setValidatedText(std::to_wstring(_id));
							selected->updateStatsAndRect();
						}
					}
				}
			}

			if (editedNextStepID)
				return;
		}

		if (const auto* mp = event.getIf<sf::Event::MouseButtonPressed>(); mp && mp->button == sf::Mouse::Button::Left && !_rect.contains(Cursors::cursor->_position)) {

			if (QuestsEditor::editor->_quest_panel->_selected.get() == this) {
				QuestsEditor::editor->_quest_panel->unselect();
			}
			_isSelected = false;
			return;
		}

		if (const auto* mr = event.getIf<sf::Event::MouseButtonReleased>(); mr && mr->button == sf::Mouse::Button::Left) {
			_isDragging = false;
			return;
		}

		if (Anubis::GUI_manager->Element_hovered.get() == this) {
			if (const auto* mp = event.getIf<sf::Event::MouseButtonPressed>(); mp && mp->button == sf::Mouse::Button::Left) {
				
				if (_isSelected) {
					_isDragging = true;
					_offset = Cursors::cursor->_position - _rect.position;
				}

				_isSelected = _rect.contains(Cursors::cursor->_position);
				QuestsEditor::editor->_quest_panel->unselect();
				QuestsEditor::editor->_quest_panel->select(std::dynamic_pointer_cast<QuestStep>(shared_from_this()));
				return;
			}
		}
	}

	void QuestStep::update() {
		if (_isDragging) {
			setPosition(Cursors::cursor->_position - _offset);
			updateStatsAndRect();
		}
	}


	void QuestStep::draw() {

		int border = 2;
		sf::RectangleShape rect(sf::Vector2f(_rect.size.x - 2 * border, _rect.size.y - 2 * border));

		sf::Color border_color = sf::Color(15, 15, 15, 255);

		if (Anubis::GUI_manager->Element_hovered.get() == this) {
			border_color = sf::Color(127, 15, 15, 255);
		}
		else if (_isSelected) {
			border_color = sf::Color(95, 15, 15, 255);
		}

		rect.setPosition(sf::Vector2f(_rect.position.x + border, _rect.position.y + border));
		rect.setFillColor(sf::Color(47, 47, 47, 255));
		rect.setOutlineThickness(2);
		rect.setOutlineColor(border_color);
		Anubis::render_window->draw(rect);

		// stats
		Anubis::render_window->draw(*_textID);

		for (auto& text : _texts) {
			Anubis::render_window->draw(*text);
		}

		for (auto& value : _values) {
			Anubis::render_window->draw(*value);
		}
	}

	QuestPanel::QuestPanel(sf::Vector2i margin) : Components::Panel(
		sf::Vector2i(QuestsEditor::editor->_name_panel->getSize().x + 4, 768 + 4),
		sf::Vector2i(QuestsEditor::editor->_name_panel->getPosition().x, QuestsEditor::editor->_name_panel->getPosition().y + QuestsEditor::editor->_name_panel->getSize().y + 4)) {

		_area.size = sf::Vector2i(832, 704);
		_area.position = getPosition() + (getSize() - _area.size)/2;

		_steps.clear();
		_selected = nullptr;
	}

	QuestPanel::~QuestPanel() {

	}

	void QuestPanel::unselect() {
		if (_selected) {
			_selected->_isSelected = false;
		}

		_selected = nullptr;
		QuestsEditor::editor->_edit_step_panel->_step = _selected;
		QuestsEditor::editor->_edit_step_panel->createScrollbar();

	}

	void QuestPanel::select(std::shared_ptr<QuestStep> step) {

		if (!step)
			return;

		step->_isSelected = true;
		_selected = step;
		QuestsEditor::editor->_edit_step_panel->_step = _selected;
		QuestsEditor::editor->_edit_step_panel->createScrollbar();
	}

	void QuestPanel::updateStepsID() {
		
		int i = 0;
		for (auto& step : _steps) {
			step->_id = i;
			i++;
		}
	}

	int QuestPanel::getNewStepID() {
		updateStepsID();

		return (int)_steps.size();
	}

	void QuestPanel::cursorHover() {
		Components::Panel::cursorHover();

		if (Anubis::GUI_manager->Element_pressed == nullptr) {
			for (auto& step : _steps) {
				step->cursorHover();
			}
		}
	}

	void QuestPanel::handleEvent(const sf::Event& event) {
		Components::Panel::handleEvent(event);

		if (_rect.contains(Cursors::cursor->_position)) {
			for (auto& step : _steps) {
				step->handleEvent(event);
			}
		}
	}

	void QuestPanel::update() {
		Components::Panel::update();

		for (auto& step : _steps) {
			step->update();
		}
	}

	void QuestPanel::draw() {
		Components::Panel::draw();
		
		std::shared_ptr<sf::Shader> shader = Anubis::shaders_manager->grid2D_shader;
		shader->setUniform("gridSize", 16.0f);
		shader->setUniform("chunkSize", 8.0f);
		shader->setUniform("gridWidth", 1.f);
		shader->setUniform("backgroundColor", sf::Glsl::Vec4(sf::Color(63, 63, 63, 255)));
		shader->setUniform("gridMainColor", sf::Glsl::Vec4(sf::Color(47, 47, 47, 255)));
		shader->setUniform("gridSecondColor", sf::Glsl::Vec4(sf::Color(47, 47, 47, 255)));
		shader->setUniform("rectPosition", sf::Vector2f(_area.position.x - 32, _area.position.y - 32));
		
		sf::RenderStates states;
		states.shader = shader.get();

		sf::RectangleShape rect(sf::Vector2f(_area.size));
		rect.setPosition(sf::Vector2f(_area.position));
		Anubis::render_window->draw(rect, states);

		for (auto& step : _steps) {
			step->draw();
		}
	}
}
