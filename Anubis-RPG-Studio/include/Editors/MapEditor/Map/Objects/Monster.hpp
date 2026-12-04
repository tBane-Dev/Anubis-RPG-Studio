#pragma once
#include "Objects/PlacedGameObject.hpp"
#include "Prefabs/GameObject.hpp"
#include "Editors/MapEditor/Map/Path.hpp"

namespace MapEditor {
	enum class MonsterState { Idle, Moving, Attacking };
	enum class Direction { Down, Left, Right, Up };

	class Monster : public PlacedGameObject {
	public:

		MonsterState _state;
		sf::Vector2f _basePosition;
		float _angle;
		float _timer;

		std::shared_ptr<MapEditor::Path> _path;

		Monster(std::weak_ptr<Prefabs::GameObject> prefab);
		~Monster();

		virtual sf::Vector2f getPosition();
		virtual void setPosition(sf::Vector2f position);

		virtual void update();
	};
}