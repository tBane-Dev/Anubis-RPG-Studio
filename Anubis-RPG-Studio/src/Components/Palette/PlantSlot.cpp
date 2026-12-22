#include "Components/Palette/PlantSlot.hpp"
#include "Prefabs/Plant.hpp"
#include "RenderWindow.hpp"
#include <cmath>

PlantSlot::PlantSlot(std::shared_ptr<Anubis::Texture> texture, std::shared_ptr<Anubis::Texture> hoverTexture, std::shared_ptr<Anubis::Texture> pressTexture, std::shared_ptr<Anubis::Texture> selectedTexture, std::shared_ptr<Anubis::Texture> selectedHoverTexture, std::shared_ptr<Anubis::Texture> selectedPressTexture, std::shared_ptr<Anubis::Texture> inactiveTexture, sf::Vector2i position) : GameObjectSlot(texture, hoverTexture, pressTexture, selectedTexture, selectedHoverTexture, selectedPressTexture, inactiveTexture, position) {

}

PlantSlot::~PlantSlot() {

}

void PlantSlot::setObject(std::shared_ptr<Object> object) {

	_object = object;

	std::shared_ptr<Prefabs::Plant> plant = std::dynamic_pointer_cast<Prefabs::Plant>(object);

	if (!plant)
		return;

	std::shared_ptr<Anubis::Model3D> model = std::make_shared<Anubis::Model3D>();

	if (plant->_plantType == Prefabs::PlantType::Reed) {
		for (auto& mesh : Anubis::generateReed(plant->_count, plant->_bottomColor, plant->_topColor, plant->_width, plant->_height, plant->_bend))
			model->addMesh(mesh);
		model->_windStrength = 0.16f * plant->_bend / plant->_height;
	}

	if (plant->_plantType == Prefabs::PlantType::Grass) {
		model->addMesh(Anubis::generateGrass(plant->_count, plant->_bottomColor, plant->_topColor, plant->_width, plant->_height, plant->_bend));
		model->_windStrength = 0.08f;
	}

	

	setModel(model);
	_modelRadius *= 0.8f;
}