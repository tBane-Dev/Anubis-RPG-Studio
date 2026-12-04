#pragma once
#include <SFML/Graphics.hpp>
#include "Prefabs/GameObject.hpp"
#include "Objects/PlacedGameObject.hpp"


namespace MapEditor {
	class Nature : public PlacedGameObject {
	public:

		Nature(std::weak_ptr<Prefabs::GameObject> prefab);
		~Nature();
	};
}