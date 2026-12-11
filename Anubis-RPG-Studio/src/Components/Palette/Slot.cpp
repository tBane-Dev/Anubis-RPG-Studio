#include "Components/Palette/Slot.hpp"

Slot::Slot(std::shared_ptr<Anubis::Texture> texture, std::shared_ptr<Anubis::Texture> hoverTexture, std::shared_ptr<Anubis::Texture> pressTexture, std::shared_ptr<Anubis::Texture> selectedTexture, std::shared_ptr<Anubis::Texture> selectedHoverTexture, std::shared_ptr<Anubis::Texture> selectedPressTexture, std::shared_ptr<Anubis::Texture> inactiveTexture, sf::Vector2i position) : ButtonWithSprite(texture, hoverTexture, pressTexture, selectedTexture, selectedHoverTexture, selectedPressTexture, inactiveTexture, position) {

}

Slot::~Slot() {

}

void Slot::setObject(std::shared_ptr<Object> object) {
	_object = object;
}