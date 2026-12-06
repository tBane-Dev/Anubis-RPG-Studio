#include "3D/Colliders/Collider.hpp"

namespace Anubis {
	Collider::Collider(ColliderType type) {
		_type = type;
		_position = sf::Vector3f(0.0f, 0.0f, 0.0f);
	}

	Collider::~Collider() {

	}

	std::vector<sf::Vector3f> Collider::getLines() {
		return std::vector<sf::Vector3f>();
	}

	std::vector<sf::Vector3f> Collider::getTriangles() {
		return std::vector<sf::Vector3f>();
	}

	bool Collider::intersectRay(sf::Vector3f origin, sf::Vector3f dir, float& distance) {
		return false;
	}

}