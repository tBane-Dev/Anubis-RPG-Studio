#include "Editors/PrefabsEditor/Palette.hpp"
#include "Editors/PrefabsEditor/Editor.hpp"

namespace PrefabsEditor {

	Palette::Palette() : Components::Palette() {

		_categories = std::make_shared<Categories>();

		_categories->addCategory(
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\natures.png"),
			ObjectType::Nature,
			[this]() { loadAll(ObjectType::Nature); } // TO-DO - must be - selectCategory
		);


		_categories->addCategory(
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\monsters.png"),
			ObjectType::Monster,
			[this]() { loadAll(ObjectType::Monster); } // TO-DO - must be - selectCategory
		);

		_categories->addCategory(
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			nullptr,
			ObjectType::None,
			[this]() { loadAll(ObjectType::None); } // TO-DO - must be - selectCategory
		);

		_categories->addCategory(
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			nullptr,
			ObjectType::None,
			[this]() { loadAll(ObjectType::None); } // TO-DO - must be - selectCategory
		);

		_categories->addCategory(
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			nullptr,
			ObjectType::None,
			[this]() { loadAll(ObjectType::None); } // TO-DO - must be - selectCategory
		);

		_tools = nullptr;

		_slots = std::make_shared<Slots>();

		setPosition(sf::Vector2i(_rect.position));

		// set the active group
		loadAll(ObjectType::Nature); // TO-DO - must be - selectCategory

		//_slots->setCategory(ObjectType::Terrain);
	}

	Palette::~Palette() {

	}

	void Palette::loadAll(ObjectType type) {
		_categories->setCategory(type);

		sf::Vector2i slotsPosition = sf::Vector2i(_rect.position.x, _categories->getPosition().y + _categories->getSize().y);
		if (_tools != nullptr) {
			slotsPosition.y += _tools->getSize().y + 16;
		}
		_slots->setPosition(slotsPosition);
		_slots->setCategory(type);

		_slots->setFunction(
			[this](std::shared_ptr<Slot> slot, int selectedSlotId) {
				
				_slots->selectSlot(selectedSlotId);

				std::weak_ptr<Prefabs::GameObject> prefab = std::dynamic_pointer_cast<Prefabs::GameObject>(slot->_object.lock());
				editor->_object = prefab;
				
				editor->_main_panel->_name->setText(prefab.lock()->_name);
				editor->_main_panel->_type->setText(ObjectTypeToWString(prefab.lock()->_type));

				// TO-DO - here early exists colliders 2D

				editor->_main_panel->setButtonsActivity();
				editor->_main_panel->setTooltips();

				editor->_animation_panel->loadStatsValues();
				editor->_animation_panel->setButtonsActivity();
				editor->_animation_panel->setTooltips();

				editor->_mesh_panel->setButtonsActivity();
			}
		);

		// add tooltips
		for (auto& slot : _slots->_slots) {
			if (std::dynamic_pointer_cast<Prefabs::GameObject>(slot->_object.lock())) {
				slot->setTooltip(256.0f, std::dynamic_pointer_cast<Prefabs::GameObject>(slot->_object.lock())->getName(), L"");
			}
		}
	}

	void Palette::draw() {
		Components::Palette::draw();
	}
}
