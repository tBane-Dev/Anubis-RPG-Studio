#pragma once
#include "Controls/ButtonWithSprite.hpp"
#include "Objects/Object.hpp"

class Slot : public Controls::ButtonWithSprite {
public:
	std::weak_ptr<Object> _object;

	Slot(
		std::shared_ptr<Anubis::Texture> texture, 
		std::shared_ptr<Anubis::Texture> hoverTexture, 
		std::shared_ptr<Anubis::Texture> pressTexture, 
		std::shared_ptr<Anubis::Texture> selectedTexture,
		std::shared_ptr<Anubis::Texture> selectedHoverTexture,
		std::shared_ptr<Anubis::Texture> selectedPressTexture,
		std::shared_ptr<Anubis::Texture> inactiveTexture, 
		sf::Vector2i position = sf::Vector2i(0, 0)
	);
	~Slot();

	virtual void setObject(std::shared_ptr<Object> object);
};
