#include "Editors/PrefabsEditor/Palette.hpp"
#include "Editors/PrefabsEditor/Editor.hpp"

namespace PrefabsEditor {

	Palette::Palette() : Components::Palette() {

		_categories = std::make_shared<Categories>();

		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\natures.png"),
			ObjectType::Nature,
			[this]() { loadAll(0); }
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
			[this]() { loadAll(1); }
		);
		_categories->_categories.back()->setTooltip(256.0f, L"Monsters", L"Select this category to place monsters");


		_categories->addCategory(
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\category_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\palette\\categories\\selected_press.png"),
			nullptr,
			ObjectType::None,
			[this]() { loadAll(2); }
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
			[this]() { loadAll(3); }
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
			[this]() { loadAll(4); }
		);

		_tools = nullptr;

		_slots = std::make_shared<Slots>();

		setPosition(sf::Vector2i(_rect.position));

		// set the active group
		loadAll(0); // TO-DO - must be - selectCategory

		//_slots->setCategory(ObjectType::Terrain);
	}

	Palette::~Palette() {

	}

	void Palette::loadAll(int index) {
		_categories->setCategory(index);

		sf::Vector2i slotsPosition = sf::Vector2i(_rect.position.x, _categories->getPosition().y + _categories->getSize().y);
		if (_tools != nullptr) {
			slotsPosition.y += _tools->getSize().y + 16;
		}
		_slots->setPosition(slotsPosition);
		_slots->setCategory(_categories->_selectedType);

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
