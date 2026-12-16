#pragma once
#include <SFML/Graphics.hpp>

enum class ObjectType { 
	None, Terrain, Monster, Nature, Water, Plant
};

class Object {
public:
	ObjectType _type;

	Object();
	virtual ~Object();
};

std::wstring ObjectTypeToWString(ObjectType type);
ObjectType WStringToObjectType(std::wstring type);