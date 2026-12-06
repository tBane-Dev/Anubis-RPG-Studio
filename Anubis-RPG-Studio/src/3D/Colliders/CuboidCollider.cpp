#include "3D/Colliders/CuboidCollider.hpp"

namespace Anubis {
	CuboidCollider::CuboidCollider() : Collider(ColliderType::Cuboid) {
		_size = sf::Vector3f(1, 1, 1);
		_rotation = Quaternion(1.0f, 0.0f, 0.0f, 0.0f);
	}

	CuboidCollider::~CuboidCollider() {

	}

	std::vector<sf::Vector3f> CuboidCollider::getLines() {
		return std::vector<sf::Vector3f>();
	}

	std::vector<sf::Vector3f> CuboidCollider::getTriangles() {
		return std::vector<sf::Vector3f>();
	}

	bool CuboidCollider::intersectRay(sf::Vector3f origin, sf::Vector3f dir, float& distance) {
		return false;
	}
}