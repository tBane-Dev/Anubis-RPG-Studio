#include "Prefabs/Plant.hpp"
#include "3D/Mesh3D.hpp"

namespace Prefabs {
	Plant::Plant(int id, std::wstring name, sf::Color bottomColor, sf::Color topColor) : Object() {
		
		_type = ObjectType::Plant;

		_id = id;
		_name = name;
		_bottomColor = bottomColor;
		_topColor = topColor;

		_texture = Anubis::generateGrassTexture(bottomColor, topColor);
	}

	Plant::~Plant() {

	}

	std::wstring Plant::getName() {
		return _name;
	}
}