#pragma once
#include "Components/Panel.hpp"
#include "Controls/NumberInput.hpp"
#include "Controls/RealInput.hpp"
#include "Controls/ButtonWithTextAndSprite.hpp"
#include "3D/Scene.hpp"
#include "3D/Model3D.hpp"
#include "3D/Colliders/Collider.hpp"

namespace ModelsEditor {
	class PreviewPanel : public Components::Panel {
	public:
		
		std::unique_ptr<sf::Text> _title;

		sf::IntRect _sceneRect;
		sf::IntRect _scenePixelRect;
		float _modelRadius;
		std::shared_ptr<Anubis::Scene> _scene;
		std::shared_ptr<Anubis::Model3D> _model;

		sf::Vector2i _lastMousePosition;
		std::shared_ptr<Anubis::Collider> _selectedCollider;
		bool _selectedColliderIsMoving;

		PreviewPanel(sf::Vector2i margin);
		~PreviewPanel();

		void loadModel(std::shared_ptr<Anubis::Model3D> model);
		void drawModel();
		void setTextInputsRange();

		void setCameraAngle(float yAngle);

		void drawSelectedColider();

		void cursorHover();
		void handleEvent(const sf::Event& event);
		void update();
		void draw();

	};
}
