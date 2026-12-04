#include "Prefabs/Water.hpp"

namespace Prefabs {
	Water::Water(int id, std::wstring name, sf::IntRect textureRect) : Object() {
		_id = id;
		_name = name;
		_type = ObjectType::Water;
		_textureRect = textureRect;
	}

	Water::~Water() {

	}

}