#pragma once
#include <SFML/Graphics.hpp>
#include "Objects/Object.hpp"

namespace Prefabs {
	class Water : public Object {
	public:
		int _id = 0;
		std::wstring _name;
		sf::IntRect _textureRect;

		Water(int id, std::wstring name, sf::IntRect textureRect);
		~Water();
	};

}
