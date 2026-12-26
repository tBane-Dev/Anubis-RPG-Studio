#pragma once
#include "GUIManager.hpp"
#include "Components/Panel.hpp"

namespace QuestsEditor {

	class QuestStepPanel : public Anubis::Element {
	public:
		sf::IntRect _rect;
		bool _isSelected = false;
		bool _isDragging = false;
		sf::Vector2i _offset;
		
		QuestStepPanel();
		~QuestStepPanel();

		void setPosition(sf::Vector2i position);

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();
	};

	class QuestPanel : public Components::Panel {
	public:

		sf::IntRect _area;
		std::vector<std::shared_ptr<QuestStepPanel>> _steps;
		std::shared_ptr<QuestStepPanel> _selected = nullptr;

		QuestPanel(sf::Vector2i margin);
		~QuestPanel();

		void unselect();
		void select(std::shared_ptr<QuestStepPanel> step);

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();
	};

}