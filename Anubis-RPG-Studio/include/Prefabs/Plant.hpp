#pragma once
#include <SFML/Graphics.hpp>
#include "Objects/Object.hpp"

namespace Prefabs {
	class Plant : public Object {
	public:
		int _id = 0;
		std::wstring _name;

		Plant(int id, std::wstring name);
		~Plant();

		std::wstring getName();
	};
}