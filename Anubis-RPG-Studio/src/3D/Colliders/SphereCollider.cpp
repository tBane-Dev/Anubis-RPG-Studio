#include "3D/Colliders/SphereCollider.hpp"

namespace Anubis {
	SphereCollider::SphereCollider() : Collider(ColliderType::Sphere){
		_radius = sf::Vector3f(1.0f, 1.0f, 1.0f);
		_segments = 32;
	}

	SphereCollider::~SphereCollider() {

	}

	std::vector<sf::Vector3f> SphereCollider::getLines() {
		std::vector<sf::Vector3f> lines;
		int segments = _segments;
		float step = 2.0f * 3.14159265f / (float)segments;

		for (int i = 0; i < segments; i++) {
			float c1 = std::cos((float)i * step);
			float s1 = std::sin((float)i * step);
			float c2 = std::cos((float)(i + 1) * step);
			float s2 = std::sin((float)(i + 1) * step);

			lines.push_back(_position + sf::Vector3f(c1 * _radius.x, 0.0f, s1 * _radius.z));
			lines.push_back(_position + sf::Vector3f(c2 * _radius.x, 0.0f, s2 * _radius.z));

			lines.push_back(_position + sf::Vector3f(c1 * _radius.x, s1 * _radius.y, 0.0f));
			lines.push_back(_position + sf::Vector3f(c2 * _radius.x, s2 * _radius.y, 0.0f));

			lines.push_back(_position + sf::Vector3f(0.0f, c1 * _radius.y, s1 * _radius.z));
			lines.push_back(_position + sf::Vector3f(0.0f, c2 * _radius.y, s2 * _radius.z));
		}

		return lines;
	}

	sf::Vector3f SphereCollider::getPoint(float phi, float theta) {
		return _position + sf::Vector3f(
			std::sin(phi) * std::cos(theta) * _radius.x,
			std::cos(phi) * _radius.y,
			std::sin(phi) * std::sin(theta) * _radius.z
		);
	}

	std::vector<sf::Vector3f> SphereCollider::getTriangles() {
		std::vector<sf::Vector3f> triangles;
		int rings = 16;
		int segments = 32;
		float pi = 3.14159265f;

		for (int i = 0; i < rings; i++) {
			float phi1 = pi * (float)i / (float)rings;
			float phi2 = pi * (float)(i + 1) / (float)rings;

			for (int j = 0; j < segments; j++) {
				float theta1 = 2.0f * pi * (float)j / (float)segments;
				float theta2 = 2.0f * pi * (float)(j + 1) / (float)segments;

				sf::Vector3f p1 = getPoint(phi1, theta1);
				sf::Vector3f p2 = getPoint(phi2, theta1);
				sf::Vector3f p3 = getPoint(phi2, theta2);
				sf::Vector3f p4 = getPoint(phi1, theta2);

				triangles.push_back(p1);
				triangles.push_back(p2);
				triangles.push_back(p3);

				triangles.push_back(p1);
				triangles.push_back(p3);
				triangles.push_back(p4);
			}
		}

		return triangles;
	}

	bool SphereCollider::intersectRay(sf::Vector3f origin, sf::Vector3f dir, float& distance) {
		sf::Vector3f oc = origin - _position;
		oc = sf::Vector3f(oc.x / _radius.x, oc.y / _radius.y, oc.z / _radius.z);
		sf::Vector3f d(dir.x / _radius.x, dir.y / _radius.y, dir.z / _radius.z);

		float a = d.dot(d);
		float b = oc.dot(d);
		float c = oc.dot(oc) - 1.0f;
		float delta = b * b - a * c;

		if (delta < 0.0f)
			return false;

		distance = (-b - std::sqrt(delta)) / a;
		return distance >= 0.0f;
	}

}