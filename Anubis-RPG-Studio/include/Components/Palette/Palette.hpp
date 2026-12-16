#pragma once
#include "GUIManager.hpp"
#include "Controls/ButtonWithSprite.hpp"
#include "Objects/Object.hpp"
#include "Controls/Scrollbar.hpp"
#include "Components/Palette/Categories.hpp"
#include "Components/Palette/Tools.hpp"
#include "Components/Palette/Tools-Terrain.hpp"
#include "Components/Palette/Slots.hpp"
#include "Objects/Terrain.hpp"
#include "Prefabs/Water.hpp"
#include "Prefabs/Plant.hpp"

namespace Components {
	class Palette : public Anubis::Element {
	public:

		static std::vector<std::shared_ptr<Terrain>> terrains;
		static std::vector<std::shared_ptr<Prefabs::Water>> waters;
		static std::vector<std::shared_ptr<Prefabs::Plant>> plants;

		sf::IntRect _rect;
		std::shared_ptr<Categories> _categories;
		std::shared_ptr<Tools> _tools;
		std::shared_ptr<Slots> _slots;

		int _minBrushSize = 1;
		int _maxBrushSize = 4;
		int _brushSize = 1;

		Palette();
		~Palette();

		sf::Vector2i getPosition();
		sf::Vector2i getSize();
		virtual void addTools();
		virtual void loadAll(int index);
		void setPosition(sf::Vector2i position);

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		void update();
		virtual void draw();
	};
}
