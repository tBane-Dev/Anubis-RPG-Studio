#pragma once
#include <SFML/Graphics.hpp>
#include "3D/Colliders/Collider.hpp"

namespace Anubis {

	class SphereCollider : public Collider {
	public:
		float _radius;
		int _segments;

		SphereCollider();
		virtual ~SphereCollider();

		virtual std::vector<sf::Vector3f> getLines();
	};
}