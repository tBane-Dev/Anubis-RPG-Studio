#pragma once
#include "Editors/MapEditor/Map/Objects/Nature.hpp"

namespace MapEditor {
	Nature::Nature(std::weak_ptr<Prefabs::GameObject> prefab) : PlacedGameObject(prefab) {
		_type = ObjectType::Nature;
	}

	Nature::~Nature() {

	}
}