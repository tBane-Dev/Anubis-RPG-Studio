#include "Components/Palette/Slot.hpp"

Slot::Slot(std::shared_ptr<Texture> texture, std::shared_ptr<Texture> hoverTexture, std::shared_ptr<Texture> pressTexture, std::shared_ptr<Texture> selectedTexture, std::shared_ptr<Texture> selectedHoverTexture, std::shared_ptr<Texture> selectedPressTexture, std::shared_ptr<Texture> inactiveTexture, sf::Vector2i position) : ButtonWithSprite(texture, hoverTexture, pressTexture, selectedTexture, selectedHoverTexture, selectedPressTexture, inactiveTexture, position) {

}

Slot::~Slot() {

}

void Slot::setObject(std::shared_ptr<Object> object) {
	_object = object;
}