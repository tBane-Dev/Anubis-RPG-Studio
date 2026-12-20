#include "Editors/BuildingsEditor/Palette.hpp"
#include "Editors/BuildingsEditor/Editor.hpp"
#include "DebugLog.hpp"

namespace BuildingsEditor {

	Palette::Palette() : Components::Palette() {

		_categories = std::make_shared<Categories>();

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\walls.png"),
			ObjectType::None,
			[this]() { loadAll(0); }
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Walls", L"Select this category to edit walls");


		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\floors.png"),
			ObjectType::None,
			[this]() { loadAll(1); }
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Floors", L"Select this category to edit floors");

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\doors.png"),
			ObjectType::None,
			[this]() { loadAll(2); }
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Doors", L"Select this category to edit doors");

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\windows.png"),
			ObjectType::None,
			[this]() { loadAll(3); }
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Windows", L"Select this category to edit windows");

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\wall_mounted.png"),
			ObjectType::None,
			[this]() { loadAll(4); }
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Wall Objects", L"Select this category to edit objects hung on walls");

		_tools = std::make_shared<ToolsTerrain>();
		_slots = std::make_shared<Slots>();


		// set the active group
		loadAll(0);
		//_slots->setCategory(ObjectType::None);
	}

	Palette::~Palette() {

	}

	void Palette::addTools() {
		
		_tools = nullptr;
	}

	void Palette::loadAll(int index) {
		_categories->setCategory(index);
		addTools();
		
		if(auto tools = std::dynamic_pointer_cast<ToolsTerrain>(_tools); tools) {
			if (tools->_toolType == ToolTerrainType::None) {
				tools->setTool(tools->_tools[0]);
			}
		}

		_slots->setCategory(_categories->_selectedType);

		_slots->setFunction(
			[this](std::shared_ptr<Slot> slot, int selectedSlotId) {
				//BuildingsEditor::editor->_building_panel->_cursorOnBuilding->_object = slot->_object;
				_slots->selectSlot(selectedSlotId);
			}
		);

		// add tooltips
		for (auto& slot : _slots->_slots) {
			if (std::dynamic_pointer_cast<Prefabs::GameObject>(slot->_object.lock())) {
				slot->setTooltip(256.0f, std::dynamic_pointer_cast<Prefabs::GameObject>(slot->_object.lock())->getName(), L"");
			}
		}

		setPosition(getPosition());
	}

	void Palette::draw() {
		Components::Palette::draw();
	}
}
