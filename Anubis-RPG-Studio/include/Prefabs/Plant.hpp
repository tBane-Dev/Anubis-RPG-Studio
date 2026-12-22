#pragma once
#include <SFML/Graphics.hpp>
#include "Objects/Object.hpp"

namespace Prefabs {
	class Plant : public Object {
	public:
		int _id = 0;
		std::wstring _name;
		sf::Color _bottomColor;
		sf::Color _topColor;

		Plant(int id, std::wstring name, sf::Color bottomColor, sf::Color topColor);
		~Plant();

		std::wstring getName();
	};
}