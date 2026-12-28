#include "Components/Palette/Tools-Terrain.hpp"
#include "RenderWindow.hpp"
#include "Theme.hpp"
#include "DebugLog.hpp"
#include <algorithm>

ToolTerrainButton::ToolTerrainButton(std::shared_ptr<Anubis::Texture> texture, std::shared_ptr<Anubis::Texture> hoverTexture, std::shared_ptr<Anubis::Texture> pressTexture, std::shared_ptr<Anubis::Texture> selectedTexture, std::shared_ptr<Anubis::Texture> selectedHoverTexture, std::shared_ptr<Anubis::Texture> selectedPressTexture, ToolTerrainType type, std::shared_ptr<Anubis::Texture> toolTexture, sf::Vector2i position) : ButtonWithSprite(texture, hoverTexture, pressTexture, selectedTexture, selectedHoverTexture, selectedPressTexture, nullptr, position) {
	_type = type;
	_toolTexture = toolTexture;
}

ToolTerrainButton::~ToolTerrainButton() {

}

void ToolTerrainButton::cursorHover() {
	if (_toolTexture)
		ButtonWithSprite::cursorHover();
}

void ToolTerrainButton::handleEvent(const sf::Event& event) {
	if (_toolTexture)
		ButtonWithSprite::handleEvent(event);
}

void ToolTerrainButton::update() {
	ButtonWithSprite::update();
}

void ToolTerrainButton::draw() {
	ButtonWithSprite::draw();

	if (_toolTexture) {
		sf::Sprite sprite(*_toolTexture->_texture);
		sprite.setPosition(sf::Vector2f(_rect.position));
		Anubis::render_window->draw(sprite);
	}
}

ToolsTerrain::ToolsTerrain() : Tools() {

	_text->setString(L"Tools");

	_prev = std::make_shared<Controls::ButtonWithSprite>(
		Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\prev.png"),
		Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\prev_hover.png"),
		Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\prev_press.png")
	);

	_next = std::make_shared<Controls::ButtonWithSprite>(
		Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\next.png"),
		Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\next_hover.png"),
		Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\next_press.png")
	);

	_inner_margin = (600 - 2 * _main_margin - 2*_outer_margin - _prev->getSize().x - _next->getSize().x - 5 * 64) / 6;
	_rect.size = sf::Vector2i(600 - 2 * _main_margin, 64 + 2 * _main_margin + _top_margin + _inner_margin);

	_selectedTool = nullptr;
	_toolType = ToolTerrainType::None;
	_page = 0;

	_prev->_onclick_func = [this]() { setPage(_page - 1); };
	_next->_onclick_func = [this]() { setPage(_page + 1); };
}

ToolsTerrain::~ToolsTerrain() {

}

void ToolsTerrain::addTool(std::shared_ptr<Anubis::Texture> texture, std::shared_ptr<Anubis::Texture> hoverTexture, std::shared_ptr<Anubis::Texture> pressTexture, std::shared_ptr<Anubis::Texture> selectedTexture, std::shared_ptr<Anubis::Texture> selectedHoverTexture, std::shared_ptr<Anubis::Texture> selectedPressTexture, ToolTerrainType type, std::shared_ptr<Anubis::Texture> toolTexture, std::function<void()> function) {
	std::shared_ptr<ToolTerrainButton> toolButton = std::make_shared<ToolTerrainButton>(texture, hoverTexture, pressTexture, selectedTexture, selectedHoverTexture, selectedPressTexture, type, toolTexture);
	toolButton->_onclick_func = function;
	_tools.push_back(toolButton);
}

void ToolsTerrain::setTool(std::shared_ptr<ToolTerrainButton> button) {

	if (button->_type == ToolTerrainType::Decrease || button->_type == ToolTerrainType::Increase)
		return;

	// cursor - always the cursor of the current page
	if (button->_type == ToolTerrainType::None) {
		for (int i = 0; i < (int)_tools.size(); i++) {
			if (isOnPage(i) && _tools[i]->_type == ToolTerrainType::None) {
				button = _tools[i];
				break;
			}
		}
	}

	if (_selectedTool) {
		_selectedTool->_isSelected = false;
	}

	_selectedTool = button;
	_toolType = _selectedTool->_type;

	for (auto& tool : _tools) {
		tool->setSelect(tool == button);
	}

	if (_selectedTool) {
		_selectedTool->_isSelected = true;
	}
}

void ToolsTerrain::setPage(int page) {
	int pagesCount = std::max(1, ((int)_tools.size() + _toolsPerPage - 1) / _toolsPerPage);
	_page = std::clamp(page, 0, pagesCount - 1);

	if (_selectedTool && _toolType == ToolTerrainType::None)
		setTool(_selectedTool);
}

bool ToolsTerrain::isOnPage(int toolIndex) {
	return toolIndex / _toolsPerPage == _page;
}

void ToolsTerrain::setPosition(sf::Vector2i position) {

	_rect.position = position + sf::Vector2i(_main_margin, _main_margin);

	int x = _rect.position.x + _outer_margin;
	int y = _rect.position.y + _outer_margin;

	_text->setPosition(sf::Vector2f(x, y));

	y += _top_margin + _inner_margin;

	_prev->setPosition(sf::Vector2i(x, y));

	x += _prev->getSize().x + _inner_margin;

	// every page uses the same places
	int firstX = x;

	for (int i = 0; i < (int)_tools.size(); i++) {
		x = firstX + (i % _toolsPerPage) * (64 + _inner_margin);
		_tools[i]->setPosition(sf::Vector2i(x, y));
	}

	x = firstX + _toolsPerPage * (64 + _inner_margin);
	_next->setPosition(sf::Vector2i(x, y));

}

void ToolsTerrain::cursorHover() {

	_prev->cursorHover();
	_next->cursorHover();

	for (int i = 0; i < (int)_tools.size(); i++)
		if (isOnPage(i)) _tools[i]->cursorHover();
}

void ToolsTerrain::handleEvent(const sf::Event& event) {
	_prev->handleEvent(event);
	_next->handleEvent(event);

	for (int i = 0; i < (int)_tools.size(); i++)
		if (isOnPage(i)) _tools[i]->handleEvent(event);
}

void ToolsTerrain::update() {

	_prev->update();
	_next->update();

	for (int i = 0; i < (int)_tools.size(); i++)
		if (isOnPage(i)) _tools[i]->update();
}

void ToolsTerrain::draw() {

	int border = 2;
	sf::RectangleShape background(sf::Vector2f(_rect.size.x - 2 * border, _rect.size.y - 2 * border));
	background.setPosition(sf::Vector2f(_rect.position.x + border, _rect.position.y + border));
	background.setFillColor(sf::Color(31, 31, 31));
	background.setOutlineThickness(2);
	background.setOutlineColor(sf::Color(63, 63, 63));
	Anubis::render_window->draw(background);

	Anubis::render_window->draw(*_text);

	_prev->draw();
	_next->draw();

	for (int i = 0; i < (int)_tools.size(); i++)
		if (isOnPage(i)) _tools[i]->draw();
}