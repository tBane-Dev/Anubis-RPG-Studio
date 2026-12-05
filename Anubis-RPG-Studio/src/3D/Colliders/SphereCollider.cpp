#include "3D/Colliders/SphereCollider.hpp"

namespace Anubis {
	SphereCollider::SphereCollider() : Collider(ColliderType::Sphere){
		_radius = 1.0f;
		_segments = 32;
	}

	SphereCollider::~SphereCollider() {

	}

	std::vector<sf::Vector3f> SphereCollider::getLines() {
		std::vector<sf::Vector3f> lines;
		int segments = _segments;
		float step = 2.0f * 3.14159265f / (float)segments;

		for (int i = 0; i < segments; i++) {
			float c1 = std::cos((float)i * step) * _radius;
			float s1 = std::sin((float)i * step) * _radius;
			float c2 = std::cos((float)(i + 1) * step) * _radius;
			float s2 = std::sin((float)(i + 1) * step) * _radius;

			lines.push_back(_position + sf::Vector3f(c1, 0.0f, s1));
			lines.push_back(_position + sf::Vector3f(c2, 0.0f, s2));

			lines.push_back(_position + sf::Vector3f(c1, s1, 0.0f));
			lines.push_back(_position + sf::Vector3f(c2, s2, 0.0f));

			lines.push_back(_position + sf::Vector3f(0.0f, c1, s1));
			lines.push_back(_position + sf::Vector3f(0.0f, c2, s2));
		}

		return lines;
	}
}