#pragma once
#include "GUIManager.hpp"
#include "SFML/Graphics.hpp"

namespace QuestsEditor {

	class Field : public Anubis::Element {
	public:

		sf::IntRect _rect;
		std::unique_ptr<sf::Text> _name;

		Field();
		~Field();

		virtual sf::IntRect getRect();
		virtual void setSize(sf::Vector2i size);
		void setName(std::wstring name);
		virtual void setPosition(sf::Vector2i position);
		virtual std::wstring getValue();
		virtual void updateScrollbar();

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();

	};
}
