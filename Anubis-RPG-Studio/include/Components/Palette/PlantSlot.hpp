#pragma once
#include "Components/Palette/GameObjectSlot.hpp"

class PlantSlot : public GameObjectSlot {
public:
	PlantSlot(
		std::shared_ptr<Anubis::Texture> texture,
		std::shared_ptr<Anubis::Texture> hoverTexture,
		std::shared_ptr<Anubis::Texture> pressTexture,
		std::shared_ptr<Anubis::Texture> selectedTexture,
		std::shared_ptr<Anubis::Texture> selectedHoverTexture,
		std::shared_ptr<Anubis::Texture> selectedPressTexture,
		std::shared_ptr<Anubis::Texture> inactiveTexture,
		sf::Vector2i position = sf::Vector2i(0, 0)
	);
	~PlantSlot();

	virtual void setObject(std::shared_ptr<Object> object);
};