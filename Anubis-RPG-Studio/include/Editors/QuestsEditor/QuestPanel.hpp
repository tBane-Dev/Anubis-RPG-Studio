#pragma once
#include "GUIManager.hpp"
#include "Components/Panel.hpp"
#include "Editors/QuestsEditor/Fields/Field.hpp"

namespace QuestsEditor {

	class QuestStep : public Anubis::Element {
	public:
		sf::IntRect _rect;
		bool _isSelected = false;
		bool _isDragging = false;
		sf::Vector2i _offset;
		std::vector<std::shared_ptr<Field>> _fields;
		std::vector<std::shared_ptr<sf::Text>> _texts;
		std::vector<std::shared_ptr<sf::Text>> _values;

		int _id = -1;
		std::unique_ptr<sf::Text> _textID;

		QuestStep(int id);
		~QuestStep();

		void setPosition(sf::Vector2i position);
		void setID(int id);
		void updateStatsAndRect();

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();
	};

	class QuestPanel : public Components::Panel {
	public:

		sf::IntRect _area;
		std::vector<std::shared_ptr<QuestStep>> _steps;
		std::shared_ptr<QuestStep> _selected = nullptr;

		QuestPanel(sf::Vector2i margin);
		~QuestPanel();

		void unselect();
		void select(std::shared_ptr<QuestStep> step);

		void updateStepsID();
		int getNewStepID();
		

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();
	};

}