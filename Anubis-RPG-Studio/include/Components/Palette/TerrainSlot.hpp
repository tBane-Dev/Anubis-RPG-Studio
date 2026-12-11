#pragma once
#include "Components/Palette/Slot.hpp"

class TerrainSlot : public Slot {
public:


	TerrainSlot(
		std::shared_ptr<Anubis::Texture> texture, 
		std::shared_ptr<Anubis::Texture> hoverTexture, 
		std::shared_ptr<Anubis::Texture> pressTexture, 
		std::shared_ptr<Anubis::Texture> selectedTexture,
		std::shared_ptr<Anubis::Texture> selectedHoverTexture,
		std::shared_ptr<Anubis::Texture> selectedPressTexture,
		std::shared_ptr<Anubis::Texture> inactiveTexture, 
		sf::Vector2i position = sf::Vector2i(0, 0)
	);
	~TerrainSlot();

	void cursorHover();
	void handleEvent(const sf::Event& event);
	void update();
	void draw();
};