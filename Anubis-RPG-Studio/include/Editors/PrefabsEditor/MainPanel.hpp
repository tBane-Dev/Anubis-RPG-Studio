#pragma once
#include "Components/Panel.hpp"
#include "Controls/TextInput.hpp"
#include "Controls/ButtonWithTextAndSprite.hpp"

namespace PrefabsEditor {
	class MainPanel : public Components::Panel {
	public:

		std::unique_ptr<sf::Text> _nameText;
		std::shared_ptr<Controls::TextInput> _name;

		std::unique_ptr<sf::Text> _typeText;
		std::shared_ptr<Controls::TextInput> _type;

		std::shared_ptr<Controls::ButtonWithTextAndSprite> _save_prefab;
		std::shared_ptr<Controls::ButtonWithTextAndSprite> _add_prefab;
		std::shared_ptr<Controls::ButtonWithTextAndSprite> _remove_prefab;

		MainPanel(sf::Vector2i margin);
		~MainPanel();

		bool edited();
		void setButtonsActivity();
		void setTooltips();

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();

	};
}
