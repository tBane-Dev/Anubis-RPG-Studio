#include "Editors/MapEditor/Palette.hpp"
#include "Editors/MapEditor/Editor.hpp"
#include "DebugLog.hpp"
#include "Prefabs/Plant.hpp"

namespace MapEditor {

	Palette::Palette() : Components::Palette() {

		_categories = std::make_shared<Categories>();

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\terrain.png"),
			ObjectType::Terrain,
			[this]() {
				loadAll(0);
			}
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Terrain", L"Select this category to paint the terrain");

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\waters.png"),
			ObjectType::Water,
			[this]() { loadAll(1); }
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Water", L"Select this category to paint the water");

		// TO-DO - add ( before that add moving/scrolling categories in palette)
		//_categories->addCategory(
		//	Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
		//	Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
		//	Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
		//	Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
		//	Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
		//	Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
		//	Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\buildings.png"),
		//	ObjectType::None,
		//	[this]() { loadAll(2); }
		//);

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\plants.png"),
			ObjectType::Plant,
			[this]() { loadAll(2); }
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Plants", L"Select this category to paint the plants");

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\natures.png"),
			ObjectType::Nature,
			[this]() { loadAll(3); }
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Nature", L"Select this category to place nature objects");

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\monsters.png"),
			ObjectType::Monster,
			[this]() { loadAll(4); }
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Monsters", L"Select this category to place monsters");

		_slots = std::make_shared<Slots>();

		// set the active group
		loadAll(0);

		std::shared_ptr<ToolsTerrain> t = std::dynamic_pointer_cast<ToolsTerrain>(_tools);
		t->setTool(t->_tools[0]);
		//_slots->setCategory(ObjectType::Terrain);
	}

	Palette::~Palette() {

	}

	void Palette::addTools() {

		if (!_categories || _categories->_selectedCategory < 0 || _categories->_selectedCategory >= (int)_categories->_categories.size()) return;

		// same tools are ignored
		if (_categories->_selectedType == _toolsCategory && _tools)
			return;

		// new tools
		_tools = nullptr;
		_toolsCategory = _categories->_selectedType;
 
		if(_categories->_selectedType == ObjectType::Terrain) {
			std::shared_ptr<ToolsTerrain> t = std::make_shared<ToolsTerrain>();
			_tools = t;

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::None,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\cursor.png"),
				[this, t]() { t->setTool(t->_tools[0]); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Cursor", L"Use this tool to select objects on the map");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Circle,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\circle.png"),
				[this, t]() {
					t->setTool(t->_tools[1]);
					if (_slots->_selectedSlot == nullptr) {
						if (_slots->_slots.size() > 0) {
							_slots->selectSlot(1);
							MapEditor::editor->_cursor_on_map->_object = _slots->_slots[1]->_object;
						}
					}
				}
			);
			t->_tools.back()->setTooltip(256.0f, L"Circular Brush", L"Use a circular brush shape to paint terrain");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Rect,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\rect.png"),
				[this, t]() { t->setTool(t->_tools[2]);

					if (_slots->_selectedSlot == nullptr) {
						if (_slots->_slots.size() > 0) {
							_slots->selectSlot(1);
							MapEditor::editor->_cursor_on_map->_object = _slots->_slots[1]->_object;
						}
					}
				}
			);
			t->_tools.back()->setTooltip(256.0f, L"Rectangular Brush", L"Use a rectangular brush shape to paint terrain");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Decrease,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\decrease.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize - 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Decrease", L"Make the brush smaller");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Increase,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\increase.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize + 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Increase", L"Make the brush bigger");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::None,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\cursor.png"),
				[this, t]() { t->setTool(t->_tools[5]); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Cursor", L"Use this tool to select objects on the map");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Raise,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\raise.png"),
				[this, t]() { t->setTool(t->_tools[6]); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Raise", L"Use this tool to raise the terrain");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Lower,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\lower.png"),
				[this, t]() { t->setTool(t->_tools[7]); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Lower", L"Use this tool to lower the terrain");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Decrease,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\decrease.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize - 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Decrease", L"Make the brush smaller");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Increase,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\increase.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize + 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Increase", L"Make the brush bigger");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::None,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\cursor.png"),
				[this, t]() { t->setTool(t->_tools[10]); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Cursor", L"Use this tool to select objects on the map");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Flatten,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\flatten.png"),
				[this, t]() { t->setTool(t->_tools[11]); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Flatten", L"Use this tool to flatten the terrain");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Slope,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\slope.png"),
				[this, t]() { t->setTool(t->_tools[12]); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Slope", L"Use this tool to make a slope on the terrain");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Decrease,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\decrease.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize - 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Decrease", L"Make the brush smaller");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Increase,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\increase.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize + 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Increase", L"Make the brush bigger");

			t->setTool(t->_tools[0]);
		}

		if (_categories->_selectedType == ObjectType::Water) {
			std::shared_ptr<ToolsTerrain> t = std::make_shared<ToolsTerrain>();
			_tools = t;

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::None,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\cursor.png"),
				[this, t]() {
					// cursor without a kind of water - waters can be selected and their level changed
					t->setTool(t->_tools[0]);
					_slots->selectSlot(-1);
					MapEditor::editor->_cursor_on_map->_object = std::weak_ptr<Object>();
				}
			);
			t->_tools.back()->setTooltip(256.0f, L"Cursor", L"Use this tool to select objects on the map");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::WaterFill,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\fill.png"),
				[this, t]() { t->setTool(t->_tools[1]); selectFirstSlot(); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Fill", L"Use this tool to fill an area with water");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::WaterSeabed,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\seabed.png"),
				[this, t]() { t->setTool(t->_tools[2]); unselectSlot(); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Seabed", L"Use this tool to shape the seabed under the water");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Decrease,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\decrease.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize - 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Decrease", L"Make the brush smaller");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Increase,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\increase.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize + 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Increase", L"Make the brush bigger");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::None,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\cursor.png"),
				[this, t]() {
					// cursor without a kind of water - waters can be selected and their level changed
					t->setTool(t->_tools[5]);
					_slots->selectSlot(-1);
					MapEditor::editor->_cursor_on_map->_object = std::weak_ptr<Object>();
				}
			);
			t->_tools.back()->setTooltip(256.0f, L"Cursor", L"Use this tool to select objects on the map");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::WaterBrush,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\water_brush.png"),
				[this, t]() { t->setTool(t->_tools[6]); selectFirstSlot(); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Brush", L"Use this tool to paint water");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::WaterEraser,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\eraser.png"),
				[this, t]() { t->setTool(t->_tools[7]); selectFirstSlot(); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Eraser", L"Use this tool to erase water");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Decrease,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\decrease.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize - 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Decrease", L"Make the brush smaller");


			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Increase,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\increase.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize + 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Increase", L"Make the brush bigger");

			t->setTool(t->_tools[0]);
		}

		if (_categories->_selectedType == ObjectType::Plant) {
			std::shared_ptr<ToolsTerrain> t = std::make_shared<ToolsTerrain>();
			_tools = t;

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::None,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\cursor.png"),
				[this, t]() {
					t->setTool(t->_tools[0]);
					_slots->selectSlot(-1);
					MapEditor::editor->_cursor_on_map->_object = std::weak_ptr<Object>();
				}
			);
			t->_tools.back()->setTooltip(256.0f, L"Cursor", L"Use this tool to select objects on the map");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::PlantBrush,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\circle.png"),
				[this, t]() { t->setTool(t->_tools[1]); selectFirstSlot(); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Brush", L"Use this tool to paint plants");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::PlantEraser,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\eraser.png"),
				[this, t]() { t->setTool(t->_tools[2]); selectFirstSlot(); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Eraser", L"Use this tool to erase plants");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Decrease,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\decrease.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize - 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Decrease", L"Make the brush smaller");

			t->addTool(
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\tool_press.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_hover.png"),
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\selected_press.png"),
				ToolTerrainType::Increase,
				Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\tools\\increase.png"),
				[this, t]() { MapEditor::editor->_palette->_brushSize = std::clamp(MapEditor::editor->_palette->_brushSize + 1, MapEditor::editor->_palette->_minBrushSize, MapEditor::editor->_palette->_maxBrushSize); }
			);
			t->_tools.back()->setTooltip(256.0f, L"Increase", L"Make the brush bigger");

			t->setTool(t->_tools[0]);
		}
	}

	// water tools need a kind of water (Ocean / Swamp / Lava)
	void Palette::selectFirstSlot() {
		if (_slots->_selectedSlot == nullptr && _slots->_slots.size() > 0) {
			_slots->selectSlot(0);
			MapEditor::editor->_cursor_on_map->_object = _slots->_slots[0]->_object;
		}
	}

	void Palette::unselectSlot() {
		_slots->selectSlot(-1);
	}

	void Palette::loadAll(int index) {
		_categories->setCategory(index);
		addTools();
		
		if (auto tools = std::dynamic_pointer_cast<ToolsTerrain>(_tools); tools) {
			if (tools->_toolType == ToolTerrainType::None) {
				tools->setTool(tools->_tools[0]);
			}
		}

		_slots->setCategory(_categories->_selectedType);

		if (_categories->_selectedType == ObjectType::Terrain) {

			_slots->setFunction(
				[this](std::shared_ptr<Slot> slot, int selectedSlotId) {

					if (auto tools = std::dynamic_pointer_cast<ToolsTerrain>(_tools); !(tools && (tools->_toolType == ToolTerrainType::Circle || tools->_toolType == ToolTerrainType::Rect))) {
						if (tools)
							tools->setTool(tools->_tools[1]);
					}

					MapEditor::editor->_cursor_on_map->_object = slot->_object;
					_slots->selectSlot(selectedSlotId);
				}
			);
		}
		else if (_categories->_selectedType == ObjectType::Water) {

			_slots->setFunction(
				[this](std::shared_ptr<Slot> slot, int selectedSlotId) {

					if (auto tools = std::dynamic_pointer_cast<ToolsTerrain>(_tools); !(tools && (tools->_toolType == ToolTerrainType::WaterFill || tools->_toolType == ToolTerrainType::WaterBrush || tools->_toolType == ToolTerrainType::WaterEraser)))
						tools->setTool(tools->_tools[1]);

					MapEditor::editor->_cursor_on_map->_object = slot->_object;
					_slots->selectSlot(selectedSlotId);
				}
			);
		}
		else if (_categories->_selectedType == ObjectType::Plant) {

			// add functions for slots
			_slots->setFunction(
				[this](std::shared_ptr<Slot> slot, int selectedSlotId) {

					if (auto tools = std::dynamic_pointer_cast<ToolsTerrain>(_tools); !(tools && (tools->_toolType == ToolTerrainType::PlantBrush || tools->_toolType == ToolTerrainType::PlantEraser)))
						tools->setTool(tools->_tools[1]);

					MapEditor::editor->_cursor_on_map->_object = slot->_object;
					_slots->selectSlot(selectedSlotId);
				}
			);

			// add tooltips
			for (auto& slot : _slots->_slots) {
				if (std::dynamic_pointer_cast<Prefabs::Plant>(slot->_object.lock())) {
					slot->setTooltip(256.0f, std::dynamic_pointer_cast<Prefabs::Plant>(slot->_object.lock())->getName(), L"");
				}
			}
		}
		else {

			// add functions for slots
			_slots->setFunction(
				[this](std::shared_ptr<Slot> slot, int selectedSlotId) {

					MapEditor::editor->_cursor_on_map->_object = slot->_object;
					_slots->selectSlot(selectedSlotId);
				}
			);

			// add tooltips
			for (auto& slot : _slots->_slots) {
				if (std::dynamic_pointer_cast<Prefabs::GameObject>(slot->_object.lock())) {
					slot->setTooltip(256.0f, std::dynamic_pointer_cast<Prefabs::GameObject>(slot->_object.lock())->getName(), L"");
				}
			}
		}

		setPosition(getPosition());
	}

	void Palette::cursorHover() {
		if (MapEditor::editor->_main_menu->_tool_palette->_checkbox->_value != 0)
			return;

		Components::Palette::cursorHover();
	}

	void Palette::handleEvent(const sf::Event& event) {
		if (MapEditor::editor->_main_menu->_tool_palette->_checkbox->_value != 0)
			return;

		Components::Palette::handleEvent(event);
	}

	void Palette::draw() {

		

		if (MapEditor::editor->_main_menu->_tool_palette->_checkbox->_value == 0) {
			Anubis::GUI_manager->setView();
			Components::Palette::draw();
		}
	}
}
