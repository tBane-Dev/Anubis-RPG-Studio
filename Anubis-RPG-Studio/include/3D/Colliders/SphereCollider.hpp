#pragma once
#include <SFML/Graphics.hpp>
#include "3D/Colliders/Collider.hpp"

namespace Anubis {

	class SphereCollider : public Collider {
	public:
		sf::Vector3f _radius;
		int _segments;

		SphereCollider();
		virtual ~SphereCollider();

		virtual std::vector<sf::Vector3f> getLines();
		sf::Vector3f getPoint(float phi, float theta);
		virtual std::vector<sf::Vector3f> getTriangles();

		virtual bool intersectRay(sf::Vector3f origin, sf::Vector3f dir, float& distance);
	};
}
