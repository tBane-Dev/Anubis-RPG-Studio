#include "Editors/QuestsEditor/QuestPanel.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Theme.hpp"
#include "RenderWindow.hpp"
#include "ShadersManager.hpp"
#include "Cursor.hpp"

namespace QuestsEditor {

	QuestStep::QuestStep(int id) {
		_rect = sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(192, 256));
		
		_isSelected = false;

		_isDragging = false;
		_offset = sf::Vector2i(0, 0);

		setID(id);
	}
	
	QuestStep::~QuestStep() {

	}

	void QuestStep::setPosition(sf::Vector2i position) {
		_rect.position = position;

		_textID->setPosition(sf::Vector2f(_rect.position + sf::Vector2i(4, 4)));
	}

	void QuestStep::setID(int id) {
		_id = id;

		_textID = std::make_unique<sf::Text>(basicFont, std::to_wstring(_id), 17u);
		_textID->setFillColor(basic_text_color);
	}


	void QuestStep::cursorHover() {
		if (_rect.contains(Cursors::cursor->_position)) {
			Anubis::GUI_manager->Element_hovered = shared_from_this();
		}
	}

	void QuestStep::handleEvent(const sf::Event& event) {

		if (const auto* mp = event.getIf<sf::Event::MouseButtonPressed>(); mp && mp->button == sf::Mouse::Button::Left && !_rect.contains(Cursors::cursor->_position)) {
			
			if (QuestsEditor::editor->_quest_panel->_selected.get() == this) {
				QuestsEditor::editor->_quest_panel->_selected = nullptr;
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
	}

	void QuestPanel::select(std::shared_ptr<QuestStep> step) {
		if (step) {
			step->_isSelected = true;
			_selected = step;
		}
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

		for (auto& step : _steps) {
			step->cursorHover();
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
