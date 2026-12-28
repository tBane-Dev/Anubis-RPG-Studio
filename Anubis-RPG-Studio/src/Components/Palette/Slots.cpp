#include "Components/Palette/Slots.hpp"
#include "Objects/Terrain.hpp"
#include "Components/Palette/Palette.hpp"
#include "Components/Palette/TerrainSlot.hpp"
#include "Components/Palette/GameObjectSlot.hpp"
#include "Components/Palette/PlantSlot.hpp"
#include "Components/Palette/Slot.hpp"
#include "Components/Palette/Tools.hpp"
#include "Components/Palette/Tools-Terrain.hpp"	
#include "PrefabsManager.hpp"
#include "RenderWindow.hpp"
#include "Theme.hpp"
#include "DebugLog.hpp"
#include "Editors/MapEditor/Editor.hpp"
#include "Editors/BuildingsEditor/Editor.hpp"
#include "TexturesManager.hpp"
#include "ShadersManager.hpp"
#include "Time.hpp"


Slots::Slots() {

	_main_margin = 16;
	_top_margin = 22;
	_outer_margin = 16;
	
	_text = std::make_unique<sf::Text>(basicFont, L"Palette", 20);
	_text->setFillColor(basic_text_color);

	_slotsCount = sf::Vector2i(6, 8);

	_inner_margin = (600 - 2 * _main_margin - 2 * _outer_margin - 32 - 6 * 80) / 5;	// 32 is scrollbar width, 80 is slot size
	_rect.size = sf::Vector2i(600 - 2 * _main_margin, _slotsCount.y*(80+_inner_margin) + 2 * _main_margin + _top_margin + _outer_margin);

	_scrollbar = nullptr;

	_selectedSlotId = -1;
	_selectedSlot = nullptr;

	_type = ObjectType::None;
	setCategory(_type);

	
}

Slots::~Slots() {

}

sf::Vector2i Slots::getPosition() {
	return _rect.position;
}

sf::Vector2i Slots::getSize() {
	return _rect.size;
}

int Slots::getSlotSize() {
	if (_type == ObjectType::Terrain || _type == ObjectType::Water) return 160;
	if (_type == ObjectType::Plant) return 120;
	return 80;
}

std::vector<std::shared_ptr<Object>> Slots::getObjects() {

	std::vector<std::shared_ptr<Object>> objects;

	if (_type == ObjectType::Terrain)
		for (auto& terrain : Components::Palette::terrains) objects.push_back(terrain);
	else if (_type == ObjectType::Water)
		for (auto& water : Components::Palette::waters) objects.push_back(water);
	else if (_type == ObjectType::Plant)
		for (auto& plant : Anubis::prefabs_manager->_plants) objects.push_back(plant);
	else
		for (auto& prefab : Anubis::prefabs_manager->getPrefabs(_type)) objects.push_back(prefab);

	return objects;
}
void Slots::setPosition(sf::Vector2i position) {

	_rect.position = position + sf::Vector2i(_main_margin, _main_margin);

	int x = _rect.position.x + _outer_margin;
	int y = _rect.position.y + _outer_margin;

	_text->setPosition(sf::Vector2f(x, y));

	// Scrollbar
	if (_scrollbar) {
		sf::Vector2i scrollbarPosition(_rect.position.x + _rect.size.x - 32 - _outer_margin, _rect.position.y + _main_margin + _top_margin);
		_scrollbar->setPosition(scrollbarPosition);
	}

	// Slots
	int slotSize = getSlotSize();

	int scrollOffset = 0;

	if (_scrollbar)
		scrollOffset = _scrollbar->getValue() % (slotSize + _inner_margin);

	for (int i = 0; i < _slots.size(); i++) {

		int slotX = i % _slotsCount.x;
		int slotY = i / _slotsCount.x;

		sf::Vector2i slotPosition(_rect.position.x + _outer_margin + slotX * (slotSize + _inner_margin), _rect.position.y + _main_margin + _top_margin + _outer_margin + slotY * (slotSize + _inner_margin) -scrollOffset);
		_slots[i]->setPosition(slotPosition);
	}
}

void Slots::createSlots(sf::Vector2i slotsCount) {
	_slots.clear();

	// Palette slots title
	std::wstring t = L"Palette";
	switch (_type) {
	case ObjectType::Terrain: t = L"Terrain"; break;
	case ObjectType::Water: t = L"Waters"; break;
	case ObjectType::Nature: t = L"Nature"; break;
	case ObjectType::Monster: t = L"Monsters"; break;
	case ObjectType::Plant: t = L"Plants"; break;
	default: t = L"Other"; break;
	}
	_text->setString(t);

	_slotsCount = slotsCount;

	// create slots
	std::shared_ptr<Anubis::Texture> slotTexture;
	std::shared_ptr<Anubis::Texture> slotHoverTexture;
	std::shared_ptr<Anubis::Texture> slotPressTexture;
	std::shared_ptr<Anubis::Texture> slotSelectedTexture;
	std::shared_ptr<Anubis::Texture> slotSelectedHoverTexture;
	std::shared_ptr<Anubis::Texture> slotSelectedPressTexture;
	std::shared_ptr<Anubis::Texture> slotInactiveTexture;

	int slotSize = getSlotSize();
	std::wstring path = L"assets\\tex\\palette\\slots\\";
	std::wstring size = std::to_wstring(slotSize);

	_inner_margin = (600 - 2 * _main_margin - 2 * _outer_margin - 32 - _slotsCount.x * slotSize) / (_slotsCount.x + 1);
	slotTexture = Anubis::textures_manager->getTexture(path + L"slot_" + size + L".png");
	slotHoverTexture = Anubis::textures_manager->getTexture(path + L"slot_" + size + L"_hover.png");
	slotPressTexture = Anubis::textures_manager->getTexture(path + L"slot_" + size + L"_press.png");
	slotSelectedTexture = Anubis::textures_manager->getTexture(path + L"selected_" + size + L".png");
	slotSelectedHoverTexture = Anubis::textures_manager->getTexture(path + L"selected_" + size + L"_hover.png");
	slotSelectedPressTexture = Anubis::textures_manager->getTexture(path + L"selected_" + size + L"_press.png");
	slotInactiveTexture = Anubis::textures_manager->getTexture(path + L"slot_" + size + L"_inactive.png");

	for (int y = 0; y < (_slotsCount.y+1); y++) {
		for (int x = 0; x < (_slotsCount.x); x++) {
			
			std::shared_ptr<Slot> slot;

			if (_type == ObjectType::Plant)
				slot = std::make_shared<PlantSlot>(
					slotTexture, 
					slotHoverTexture, 
					slotPressTexture, 
					slotSelectedTexture, 
					slotSelectedHoverTexture, 
					slotSelectedPressTexture,
					slotInactiveTexture
				);
			else if (_type == ObjectType::Terrain || _type == ObjectType::Water)
				slot = std::make_shared<TerrainSlot>(
					slotTexture, 
					slotHoverTexture, 
					slotPressTexture, 
					slotSelectedTexture, 
					slotSelectedHoverTexture, 
					slotSelectedPressTexture, 
					slotInactiveTexture, 
					sf::Vector2i(0, 0)
				);
			else
				slot = std::make_shared<GameObjectSlot>(
					slotTexture, 
					slotHoverTexture, 
					slotPressTexture, 
					slotSelectedTexture, 
					slotSelectedHoverTexture, 
					slotSelectedPressTexture, 
					slotInactiveTexture, 
					sf::Vector2i(0, 0)
				);

			slot->setActive(false);
			_slots.push_back(slot);

		}
	}
}

void Slots::generateScrollbar() {
	sf::Vector2i scrollbarPosition = sf::Vector2i(_rect.position.x + _rect.size.x - 32 - _outer_margin, _rect.position.y + _main_margin + _top_margin);
	sf::Vector2i scrollbarSize = sf::Vector2i(32, _rect.size.y - 2 * _main_margin - _top_margin);

	int rowHeight = getSlotSize() + _inner_margin;
	int rowsTotal = (int)std::ceil((float)getObjects().size() / (float)_slotsCount.x);
	int maxValue = std::max(0, (rowsTotal - _slotsCount.y) * rowHeight);
	int scrollStep = rowHeight / 4;

	if (getSlotSize() == 80)
		scrollStep = rowHeight / 10;

	_scrollbar = std::make_shared<Controls::Scrollbar>(scrollbarPosition.x, scrollbarPosition.y, scrollbarSize.x, scrollbarSize.y, 0, maxValue, _slotsCount.y * rowHeight, 0);
	_scrollbar->setScrollArea(std::make_shared<sf::IntRect>(
		sf::Vector2i(_rect.position.x + _outer_margin, _rect.position.y + _main_margin + _top_margin + _outer_margin),
		sf::Vector2i(_rect.size.x - 32 - 2 * _outer_margin, _rect.size.y - 2 * _main_margin - _top_margin - _outer_margin)),
		scrollStep);

	_scrollbar->_func = [this]() {
		updateObjects();
		setPosition(_rect.position - sf::Vector2i(_main_margin, _main_margin));
	};
}

void Slots::loadObjects() {

	selectSlot(_selectedSlotId);

	std::vector<std::shared_ptr<Object>> objects = getObjects();

	for (int i = 0; i < _slots.size(); i++) {
		if (i < objects.size()) {
			_slots[i]->setObject(objects[i]);
			_slots[i]->setActive(true);
		}
		else {
			_slots[i]->_object = std::weak_ptr<Object>();
			_slots[i]->setActive(false);
		}
	}
}

void Slots::updateObjects() {

	int startIndex = _scrollbar->getValue() / (getSlotSize() + _inner_margin) * _slotsCount.x;

	selectSlot(_selectedSlotId);

	std::vector<std::shared_ptr<Object>> objects = getObjects();

	for (int i = 0; i < _slots.size(); i++) {
		if (i + startIndex < objects.size()) {
			_slots[i]->_object = objects[i + startIndex];
			_slots[i]->setActive(true);
		}
		else {
			_slots[i]->_object = std::weak_ptr<Object>();
			_slots[i]->setActive(false);
		}
	}
}

void Slots::setCategory(ObjectType type) {

	if (_type != type) {
		_type = type;
		selectSlot(-1);
	}

	sf::Vector2i slotsCount(6, 9);

	if (getSlotSize() == 160) slotsCount = sf::Vector2i(3, 3);
	if (getSlotSize() == 120) slotsCount = sf::Vector2i(4, 4);

	createSlots(slotsCount);
	_rect.size = sf::Vector2i(600 - 2 * _main_margin, _slotsCount.y * (getSlotSize() + _inner_margin) + 2 * _main_margin + _top_margin + _outer_margin);


	generateScrollbar();
	loadObjects();

	setPosition(getPosition() - sf::Vector2i(_main_margin, _main_margin));
}

void Slots::setFunction(std::function<void(std::shared_ptr<Slot> slot, int selectedSlotId)> function) {


	for (int i = 0; i < _slots.size(); i++) {

		std::shared_ptr<Slot> slot = _slots[i];

		slot->_onclick_func = [this, slot, i, function]() {

			if (!slot->_object.expired()) {
				int slotHeight = getSlotSize() + _inner_margin;
				int startIndex = _scrollbar->getValue() / (slotHeight) * _slotsCount.x;
				function(slot, i + startIndex);
			}
			};
	}
}
void Slots::selectSlot(int selectedSlotId) {

	if (_selectedSlot != nullptr) {
		_selectedSlot->_isSelected = false;
	}

	_selectedSlotId = selectedSlotId;

	if (_selectedSlotId < 0) {
		_selectedSlot = nullptr;
		return;
	}

	int slotHeight = getSlotSize() + _inner_margin;

	int startIndex = _scrollbar->getValue() / slotHeight * _slotsCount.x;
	int localSlotId = selectedSlotId - startIndex;

	if (localSlotId < 0 || localSlotId >= _slots.size()) {
		_selectedSlot = nullptr;
		return;
	}

	_selectedSlot = _slots[localSlotId];

	if (_selectedSlot != nullptr) {
		_selectedSlot->_isSelected = true;
	}
}

void Slots::selectLastSlot() {

	std::vector<std::shared_ptr<Prefabs::GameObject>> prefabs = Anubis::prefabs_manager->getPrefabs(_type);
	_selectedSlotId = prefabs.size() - 1;
	selectSlot(_selectedSlotId);
}

sf::FloatRect Slots::getSlotsRect() {


	return sf::FloatRect(
		sf::Vector2f((float)_rect.position.x, (float)_rect.position.y + _main_margin + _top_margin + _outer_margin),
		sf::Vector2f((float)_rect.size.x - 32.f, (float)(_rect.size.y - 2 * _main_margin - _top_margin - _outer_margin))
	);
}


void Slots::cursorHover() {

	if (sf::IntRect(getSlotsRect()).contains(Cursors::cursor->_position)) {
		for (auto& slot : _slots) {
			slot->cursorHover();
		}
	}
	
	_scrollbar->cursorHover();
}

void Slots::handleEvent(const sf::Event& event) {
	if (sf::IntRect(getSlotsRect()).contains(Cursors::cursor->_position)) {
		for (auto& slot : _slots) {
			slot->handleEvent(event);
		}
	}


	_scrollbar->handleEvent(event);
}

void Slots::update() {

	for (auto& slot : _slots) {
		slot->update();
	}

	_scrollbar->update();
}

void Slots::draw() {

	int border = 2;
	sf::RectangleShape background(sf::Vector2f(_rect.size.x - 2 * border, _rect.size.y - 2 * border));
	background.setPosition(sf::Vector2f(_rect.position.x + border, _rect.position.y + border));
	background.setFillColor(sf::Color(31, 31, 31));
	background.setOutlineThickness(2);
	background.setOutlineColor(sf::Color(63, 63, 63));
	Anubis::render_window->draw(background);

	Anubis::render_window->draw(*_text);

	_scrollbar->draw();

	sf::FloatRect slotsRect = getSlotsRect();
	sf::View view(slotsRect);

	sf::FloatRect vp(
		sf::Vector2f(
			slotsRect.position.x / Anubis::GUI_manager->_view.getSize().x,
			slotsRect.position.y / Anubis::GUI_manager->_view.getSize().y
		),

		sf::Vector2f(
			slotsRect.size.x / Anubis::GUI_manager->_view.getSize().x,
			slotsRect.size.y / Anubis::GUI_manager->_view.getSize().y
		)
	);

	view.setViewport(vp);
	Anubis::render_window->setView(view);

	if (_type == ObjectType::Terrain || _type == ObjectType::Water) {
		Anubis::shaders_manager->terrain2D_shader->setUniform("resolution", sf::Vector2f(Anubis::render_window->getSize()));
		Anubis::shaders_manager->terrain2D_shader->setUniform("time", Anubis::currentTime.asSeconds());
	}

	for (auto& slot : _slots) {
		slot->draw();
	}
}

