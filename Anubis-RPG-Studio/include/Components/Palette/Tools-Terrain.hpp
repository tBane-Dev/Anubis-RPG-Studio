#pragma once
#include "Controls/ButtonWithSprite.hpp"
#include "Components/Palette/Tools.hpp"
#include "Objects/Object.hpp"
#include "TexturesManager.hpp"

enum class ToolTerrainType { 
	None, Circle, Rect, Decrease, Increase, 
	Raise, Lower, 
	Flatten, Slope, 
	WaterFill, WaterSeabed, 
	WaterBrush, WaterEraser,  
	PlantBrush, PlantEraser
};

class ToolTerrainButton : public Controls::ButtonWithSprite {
public:
	ToolTerrainType _type = ToolTerrainType::None;
	std::shared_ptr<Anubis::Texture> _toolTexture;

	ToolTerrainButton(
		std::shared_ptr<Anubis::Texture> texture, 
		std::shared_ptr<Anubis::Texture> hoverTexture, 
		std::shared_ptr<Anubis::Texture> pressTexture, 
		std::shared_ptr<Anubis::Texture> selectedTexture, 
		std::shared_ptr<Anubis::Texture> selectedHoverTexture, 
		std::shared_ptr<Anubis::Texture> selectedPressTexture, 
		ToolTerrainType type,
		std::shared_ptr<Anubis::Texture> toolTexture, 
		sf::Vector2i position = sf::Vector2i(0, 0)
	);
	~ToolTerrainButton();

	void cursorHover();
	void handleEvent(const sf::Event& event);
	void update();
	void draw();
};

class ToolsTerrain : public Tools {
public:
	
	std::shared_ptr<Controls::ButtonWithSprite> _prev, _next;
	std::vector<std::shared_ptr<ToolTerrainButton>> _tools;
	std::shared_ptr<ToolTerrainButton> _selectedTool = nullptr;
	ToolTerrainType _toolType = ToolTerrainType::None;
	int _page = 0;
	int _toolsPerPage = 5;

	ToolsTerrain();
	~ToolsTerrain();

	void addTool(
		std::shared_ptr<Anubis::Texture> texture, 
		std::shared_ptr<Anubis::Texture> hoverTexture, 
		std::shared_ptr<Anubis::Texture> pressTexture, 
		std::shared_ptr<Anubis::Texture> selectedTexture, 
		std::shared_ptr<Anubis::Texture> selectedHoverTexture, 
		std::shared_ptr<Anubis::Texture> selectedPressTexture, 
		ToolTerrainType type,
		std::shared_ptr<Anubis::Texture> toolTexture, 
		std::function<void()> function
	);
	void setTool(std::shared_ptr<ToolTerrainButton> button);
	void setPage(int page);
	bool isOnPage(int toolIndex);
	virtual void setPosition(sf::Vector2i position);

	virtual void cursorHover();
	virtual void handleEvent(const sf::Event& event);
	virtual void update();
	virtual void draw();
};