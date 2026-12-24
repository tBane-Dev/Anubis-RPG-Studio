#include "Components/Palette/Palette.hpp"
#include "Editors/MapEditor/Editor.hpp"
#include "PrefabsManager.hpp"
#include "RenderWindow.hpp"
#include "Cursor.hpp"
#include "Editors/MapEditor/Map/CursorOnMap.hpp"
#include "DebugLog.hpp"
#include "Editors/BuildingsEditor/Editor.hpp"
#include <queue>

namespace Components {

	std::vector<std::shared_ptr<Terrain>> Palette::terrains;
	std::vector<std::shared_ptr<Prefabs::Water>> Palette::waters;
	std::vector<std::shared_ptr<Prefabs::Plant>> Palette::plants;

	Palette::Palette() : Element() {


		if (Palette::terrains.empty()) {
			// 8 terrains of the smooth map: water, beach, meadow, swamp, bog, highland, dry lava, lava
			// rect = the terrain in tileset.png (one column, every terrain is a square)
			int size = (int)Anubis::textures_manager->getTexture(L"assets\\tex\\terrain.png")->_texture->getSize().x;

			for (int i = 0; i < 8; i++)
				Palette::terrains.emplace_back(std::make_shared<Terrain>(i, sf::IntRect(sf::Vector2i(0, i * size), sf::Vector2i(size, size))));
		}

		if (Palette::waters.empty()) {
			// category Waters: preview = rows of assets\tex\palette\waters.png (animated by the terrain2D shader)
			Palette::waters.emplace_back(std::make_shared<Prefabs::Water>(0, L"Ocean", sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(64, 64))));
			Palette::waters.emplace_back(std::make_shared<Prefabs::Water>(1, L"Swamp", sf::IntRect(sf::Vector2i(0, 64), sf::Vector2i(64, 64))));
			Palette::waters.emplace_back(std::make_shared<Prefabs::Water>(2, L"Lava", sf::IntRect(sf::Vector2i(0, 128), sf::Vector2i(64, 64))));
		}

		if (Palette::plants.empty()) {
			// height = 1.0f
			Palette::plants.emplace_back(std::make_shared<Prefabs::Plant>(0, L"Green Grass", Prefabs::PlantType::Grass, 100, sf::Color(25, 88, 34), sf::Color(55, 150, 54), 1.0f, 1.0f, 1.0f));
			Palette::plants.emplace_back(std::make_shared<Prefabs::Plant>(1, L"Dark Green Grass", Prefabs::PlantType::Grass, 100, sf::Color(12, 50, 22), sf::Color(30, 95, 40), 1.0f, 1.0f, 1.0f));
			Palette::plants.emplace_back(std::make_shared<Prefabs::Plant>(2, L"Dry Grass", Prefabs::PlantType::Grass, 100, sf::Color(98, 88, 38), sf::Color(196, 170, 88), 1.0f, 1.0f, 1.0f));
			Palette::plants.emplace_back(std::make_shared<Prefabs::Plant>(3, L"Dark Dry Grass", Prefabs::PlantType::Grass, 100, sf::Color(58, 46, 24), sf::Color(128, 102, 54), 1.0f, 1.0f, 1.0f));

			Palette::plants.emplace_back(std::make_shared<Prefabs::Plant>(4, L"Green Reed", Prefabs::PlantType::Reed, 9, sf::Color(70, 85, 35), sf::Color(165, 165, 80), 2.0f, 16.0f, 0.5f));
			Palette::plants.emplace_back(std::make_shared<Prefabs::Plant>(5, L"Dark Green Reed", Prefabs::PlantType::Reed, 9, sf::Color(45, 60, 28), sf::Color(110, 125, 60), 2.0f, 16.0f, 0.5f));
		}

		sf::Vector2i size;
		size.x = 600;
		size.y = Anubis::render_window->getSize().y - MapEditor::editor->_main_menu->getSize().y;
		_rect = sf::IntRect(sf::Vector2i(Anubis::render_window->getSize().x - size.x, MapEditor::editor->_main_menu->getSize().y), size);

		_categories = std::make_shared<Categories>();
		_tools = std::make_shared<ToolsTerrain>();
		_slots = std::make_shared<Slots>();

		_minBrushSize = 0;
		_maxBrushSize = 5;
		_brushSize = 2;

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			nullptr,
			ObjectType::None,
			[this]() {
				loadAll(0);
			}
		);

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			nullptr, 
			ObjectType::None,
			[this]() {
				loadAll(1);
			}
		);

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			nullptr, 
			ObjectType::None,
			[this]() {
				loadAll(2);
			}
		);

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			nullptr, 
			ObjectType::None,
			[this]() {
				loadAll(3);
			}
		);

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			nullptr,
			ObjectType::None,
			[this]() {
				loadAll(4);
			}
		);

		// set the active group
		loadAll(0);

		if (auto tools = std::dynamic_pointer_cast<ToolsTerrain>(_tools)) {
			tools->setTool(nullptr);
		}
	}

	Palette::~Palette() {

	}	

	sf::Vector2i Palette::getPosition() {
		return _rect.position;
	}

	sf::Vector2i Palette::getSize() {
		return _rect.size;
	}

	void Palette::addTools() {
		_tools = nullptr;
	}

	void Palette::loadAll(int index) {
		_categories->setCategory(index);
		addTools();
		

		_slots->setCategory(_categories->_selectedType);
		
		setPosition(getPosition());
	}

	void Palette::setPosition(sf::Vector2i position) {

		_rect.position = position;

		int margin = 16;

		// Categories
		_categories->setPosition(position);

		// Tools + Slots
		if (_tools) {
			_tools->setPosition(position + sf::Vector2i(0, _categories->getSize().y + margin));
			_slots->setPosition(position + sf::Vector2i(0, _categories->getSize().y + margin + _tools->getSize().y + margin));
		}
		else {
			_slots->setPosition(position + sf::Vector2i(0, _categories->getSize().y + margin));
		}
	}

	void Palette::cursorHover() {
		
		if (_rect.contains(Cursors::cursor->_position)) {
			Anubis::GUI_manager->Element_hovered = shared_from_this();
		}

		_categories->cursorHover();

		if (_tools != nullptr)
			_tools->cursorHover();

		_slots->cursorHover();

	}

	void Palette::handleEvent(const sf::Event& event) {

		if (Anubis::GUI_manager->Element_hovered.get() == this) {
			if (const auto* mbp = event.getIf<sf::Event::MouseButtonPressed>(); mbp && mbp->button == sf::Mouse::Button::Left) {
				Anubis::GUI_manager->Element_pressed = shared_from_this();
			}
		}

		if (Anubis::GUI_manager->Element_pressed.get() == this) {
			if (const auto* mbr = event.getIf<sf::Event::MouseButtonReleased>(); mbr && mbr->button == sf::Mouse::Button::Left) {
				Anubis::GUI_manager->Element_pressed = nullptr;
			}
		}

		_categories->handleEvent(event);

		if (_tools != nullptr)
			_tools->handleEvent(event);

		_slots->handleEvent(event);

	}

	void Palette::update() {

		_categories->update();

		if (_tools != nullptr)
			_tools->update();

		_slots->update();

	}

	void Palette::draw() {

		Anubis::GUI_manager->setView();

		sf::RectangleShape rect(sf::Vector2f(_rect.size));
		rect.setFillColor(sf::Color(31, 31, 31));
		rect.setPosition(sf::Vector2f(_rect.position));
		Anubis::render_window->draw(rect);

		_categories->draw();
		if (_tools != nullptr)
			_tools->draw();
		_slots->draw();

		Anubis::GUI_manager->setView();

	}

}