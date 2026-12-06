#pragma once
#include <SFML/Graphics.hpp>
#include "3D/Colliders/Collider.hpp"
#include "3D/Quaternion.hpp"

namespace Anubis {

	class CuboidCollider : public Collider {
	public:
		sf::Vector3f _size;
		Quaternion _rotation;
		
		CuboidCollider();
		virtual ~CuboidCollider();

		virtual std::vector<sf::Vector3f> getLines();
		virtual std::vector<sf::Vector3f> getTriangles();

		virtual bool intersectRay(sf::Vector3f origin, sf::Vector3f dir, float& distance);
	};
}