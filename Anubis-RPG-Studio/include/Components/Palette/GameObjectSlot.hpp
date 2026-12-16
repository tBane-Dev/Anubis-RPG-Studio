#pragma once
#include "Components/Palette/Slot.hpp"
#include "Objects/Object.hpp"
#include "3D/Scene.hpp"

class GameObjectSlot : public Slot {
public:
	
	// TO-DO - to remove
	std::shared_ptr<Anubis::Texture> _objectTexture;
	std::shared_ptr<sf::Sprite> _objectSprite;
	//

	std::shared_ptr<Anubis::Scene> _scene;
	std::shared_ptr<Anubis::Model3D> _model;
	float _modelRadius;

	GameObjectSlot(
		std::shared_ptr<Anubis::Texture> texture, 
		std::shared_ptr<Anubis::Texture> hoverTexture, 
		std::shared_ptr<Anubis::Texture> pressTexture, 
		std::shared_ptr<Anubis::Texture> selectedTexture,
		std::shared_ptr<Anubis::Texture> selectedHoverTexture,
		std::shared_ptr<Anubis::Texture> selectedPressTexture,
		std::shared_ptr<Anubis::Texture> inactiveTexture, 
		sf::Vector2i position = sf::Vector2i(0, 0)
	);
	~GameObjectSlot();

	virtual void setObject(std::shared_ptr<Object> object);
	void setModel(std::shared_ptr<Anubis::Model3D> model);

	void drawModel();

	void cursorHover();
	void handleEvent(const sf::Event& event);
	void update();
	void draw();
};
