#pragma once
#include "GUIManager.hpp"
#include "SFML/Graphics.hpp"

namespace QuestsEditor {

	class Field : public Anubis::Element {
	public:

		sf::IntRect _rect;
		sf::Color _backgroundColor;
		std::unique_ptr<sf::Text> _name;

		Field();
		~Field();

		void setBackgroundColor(sf::Color color);
		sf::IntRect getRect();
		void setSize(sf::Vector2i size);
		void setPosition(sf::Vector2i position);
		void setName(std::wstring title);

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void update();
		virtual void draw();

	};
}
