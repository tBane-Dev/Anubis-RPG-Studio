#include "Prefabs/Plant.hpp"

namespace Prefabs {
	Plant::Plant(int id, std::wstring name) : Object() {
		_id = id;
		_name = name;
		_type = ObjectType::Plant;
	}

	Plant::~Plant() {

	}

	std::wstring Plant::getName() {
		return _name;
	}
}