#pragma once
#include <SFML/Graphics.hpp>

namespace Anubis {

	enum class ColliderType {Sphere, Cuboid};

	class Collider {
	public:
		ColliderType _type;
		sf::Vector3f _position;
		
		Collider(ColliderType type);
		virtual ~Collider();

		virtual std::vector<sf::Vector3f> getLines();
		virtual std::vector<sf::Vector3f> getTriangles();

		virtual bool intersectRay(sf::Vector3f origin, sf::Vector3f dir, float& distance);
	};
}