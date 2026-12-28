#include "Editors/PrefabsEditor/MainPanel.hpp"
#include "Editors/PrefabsEditor/Editor.hpp"
#include "Editors/MapEditor/Editor.hpp"

#include "Theme.hpp"
#include "RenderWindow.hpp"
#include "DebugLog.hpp"
#include "Prefabs/Monster.hpp"
#include "Prefabs/Nature.hpp"
#include "PrefabsManager.hpp"

namespace PrefabsEditor {

	MainPanel::MainPanel(sf::Vector2i margin) : Panel(sf::Vector2i(420, 850), sf::Vector2i(margin.x, PrefabsEditor::editor->_main_menu->getSize().y + margin.y)) {

		_nameText = std::make_unique<sf::Text>(basicFont, L"Name", 20);
		_nameText->setFillColor(basic_text_color);
		_nameText->setPosition(sf::Vector2f(_rect.position.x + 16, _rect.position.y + 24));

		_name = std::make_shared<Controls::TextInput>(sf::Vector2i(384, 48), L"Type here", 20, 20);
		_name->setPosition(sf::Vector2i(_rect.position.x + 16, _nameText->getGlobalBounds().position.y + 32));

		_typeText = std::make_unique<sf::Text>(basicFont, L"Type", 20);
		_typeText->setFillColor(basic_text_color);
		_typeText->setPosition(sf::Vector2f(_rect.position.x + 16, _name->getPosition().y + _name->getSize().y + 32));

		_type = std::make_shared<Controls::TextInput>(sf::Vector2i(384, 48), L"Type here", 20, 20);
		_type->setPosition(sf::Vector2i(_rect.position.x + 16, _typeText->getGlobalBounds().position.y + 32));
		_type->setText(L"None");

		sf::Vector2i startPosition;
		startPosition.x = getPosition().x + (getSize().x - 380) / 2;
		startPosition.y = _margin + getPosition().y + 512 + 16;
		int distance_between_buttons = 16;

		_save_prefab = std::make_shared<Controls::ButtonWithTextAndSprite>(
			L"Save prefab",
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton_inactive.png"),
			sf::Vector2i(startPosition.x, startPosition.y)
		);

		_add_prefab = std::make_shared<Controls::ButtonWithTextAndSprite>(
			L"Add prefab",
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton_inactive.png"),
			sf::Vector2i(startPosition.x, startPosition.y + _save_prefab->getSize().y + distance_between_buttons)
		);

		_remove_prefab = std::make_shared<Controls::ButtonWithTextAndSprite>(
			L"Remove prefab",
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton_hover.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton_press.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\editors_ui\\largeButton_inactive.png"),
			sf::Vector2i(startPosition.x, _add_prefab->getPosition().y + _add_prefab->getSize().y + distance_between_buttons)
		);

		setButtonsActivity();
		setTooltips();

		_name->_onEditedFunction = [this]() {
			editor->_main_panel->setButtonsActivity();
			editor->_main_panel->setTooltips();
		};

		_type->_onEditedFunction = [this]() {
			editor->_main_panel->setButtonsActivity();
			editor->_main_panel->setTooltips();
			};

		_save_prefab->_onclick_func = [this]() {

			if (PrefabsEditor::editor->_object.expired())
				return;

			

			auto oldPrefab = PrefabsEditor::editor->_object.lock();

			if (!oldPrefab)
				return;

			std::shared_ptr<Prefabs::GameObject> prefab;

			if (_type->getText() == L"Monster") {
				prefab = std::make_shared<Prefabs::Monster>(
					_name->getText(),
					4,
					Anubis::models_manager->getModel(_name->getText())
				);
			}
			else if (_type->getText() == L"Nature") {
				prefab = std::make_shared<Prefabs::Nature>(
					_name->getText(),
					Anubis::models_manager->getModel(_name->getText())
				);
			}
			else {
				return;
			}


			MapEditor::editor->_game_objects->replacePrefab(oldPrefab, prefab);
			if (MapEditor::editor->_cursor_on_map->_object.lock() == oldPrefab) MapEditor::editor->_cursor_on_map->_object = prefab;

			auto prefabs = Anubis::prefabs_manager->getPrefabs(prefab->_type);
			int index = std::find(prefabs.begin(), prefabs.end(), oldPrefab) - prefabs.begin();
			
			Anubis::prefabs_manager->replacePrefab(oldPrefab, prefab);

			if (MapEditor::editor->_palette->_categories->_selectedType != prefab->_type)
				MapEditor::editor->_palette->loadAll(MapEditor::editor->_palette->_categories->getCategoryIndex(prefab->_type));
			else
				MapEditor::editor->_palette->loadAll(MapEditor::editor->_palette->_categories->_selectedCategory);

			PrefabsEditor::editor->_object = prefab;

			if (PrefabsEditor::editor->_palette->_categories->_selectedType != prefab->_type)
				PrefabsEditor::editor->_palette->loadAll(PrefabsEditor::editor->_palette->_categories->getCategoryIndex(prefab->_type));
			else
				PrefabsEditor::editor->_palette->loadAll(PrefabsEditor::editor->_palette->_categories->_selectedCategory);

			PrefabsEditor::editor->_palette->_slots->selectSlot(index);
			PrefabsEditor::editor->_palette->_slots->_scrollbar->setValue(PrefabsEditor::editor->_palette->_slots->_scrollbar->_max_value);
			PrefabsEditor::editor->_palette->_slots->updateObjects();
			PrefabsEditor::MainPanel::setButtonsActivity();
			PrefabsEditor::MainPanel::setTooltips();

			};

		_add_prefab->_onclick_func = [this]() {

			

			std::shared_ptr<Prefabs::GameObject> prefab;

			if (_type->getText() == L"Monster") {
				prefab = std::make_shared<Prefabs::Monster>(
					_name->getText(),
					4,
					Anubis::models_manager->getModel(_name->getText())
				);
			}
			else if (_type->getText() == L"Nature") {
				prefab = std::make_shared<Prefabs::Nature>(
					_name->getText(),
					Anubis::models_manager->getModel(_name->getText())
				);
			}
			else {
				return;
			}

			Anubis::prefabs_manager->addPrefab(prefab);
			PrefabsEditor::editor->_object = prefab;

			if (PrefabsEditor::editor->_palette->_categories->_selectedType != prefab->_type)
				PrefabsEditor::editor->_palette->loadAll(PrefabsEditor::editor->_palette->_categories->getCategoryIndex(prefab->_type));
			else
				PrefabsEditor::editor->_palette->loadAll(PrefabsEditor::editor->_palette->_categories->_selectedCategory);

			PrefabsEditor::editor->_palette->_slots->selectLastSlot();
			PrefabsEditor::editor->_palette->_slots->_scrollbar->setValue(PrefabsEditor::editor->_palette->_slots->_scrollbar->_max_value);
			PrefabsEditor::editor->_palette->_slots->updateObjects();
			PrefabsEditor::MainPanel::setButtonsActivity();
			PrefabsEditor::MainPanel::setTooltips();


		};

		_remove_prefab->_onclick_func = [this]() {
				auto object = PrefabsEditor::editor->_object.lock();

				if (!object)
					return;

				int objectID = Anubis::prefabs_manager->getPrefabIndex(object);

				if (objectID != -1) {

					MapEditor::editor->_cursor_on_map->_object = std::weak_ptr<Prefabs::GameObject>();

					// rove from all places where this prefab is used
					
					auto prefabs = Anubis::prefabs_manager->getPrefabs(object->_type);
					int newID = (int)(std::find(prefabs.begin(), prefabs.end(), object) - prefabs.begin());
					//DebugLog(L"find newID: " + std::to_wstring(newID) + L" / size: " + std::to_wstring(prefabs.size()));

					MapEditor::editor->_cursor_on_map->removeFromSelected(object);
					MapEditor::editor->_map->removeGameObjectsFromChunksByPrefab(object);
					MapEditor::editor->_game_objects->removeGameObjectsByPrefab(object);
					Anubis::prefabs_manager->removePrefab(object);

					// reload Prefabs Editor Palette
					if (PrefabsEditor::editor->_palette->_categories->_selectedType != object->_type)
						PrefabsEditor::editor->_palette->loadAll(PrefabsEditor::editor->_palette->_categories->getCategoryIndex(object->_type));
					else
						PrefabsEditor::editor->_palette->loadAll(PrefabsEditor::editor->_palette->_categories->_selectedCategory);
					
					if (newID >= Anubis::prefabs_manager->getPrefabs(PrefabsEditor::editor->_palette->_categories->_selectedType).size())
						newID = Anubis::prefabs_manager->getPrefabs(PrefabsEditor::editor->_palette->_categories->_selectedType).size() - 1;

					PrefabsEditor::editor->_palette->_slots->selectSlot(newID);
					PrefabsEditor::editor->_palette->_slots->updateObjects();

					editor->_object = std::weak_ptr<Prefabs::GameObject>();
					editor->_main_panel->_name->setText(L"");
					editor->_main_panel->_type->setText(L"");

					if (newID >= 0 && PrefabsEditor::editor->_palette->_slots->_selectedSlot) {
						// load all stuff
						std::shared_ptr<Prefabs::GameObject> newObject = std::dynamic_pointer_cast<Prefabs::GameObject>(PrefabsEditor::editor->_palette->_slots->_selectedSlot->_object.lock());

						editor->_object = newObject;

						editor->_main_panel->_name->setText(newObject->_name);
						editor->_main_panel->_type->setText(ObjectTypeToWString(newObject->_type));

					}

					// reload Map Editor Palette
					MapEditor::editor->_palette->loadAll(MapEditor::editor->_palette->_categories->_selectedCategory);
					MapEditor::editor->_palette->_slots->_scrollbar->setValue(0);
					MapEditor::editor->_palette->_slots->updateObjects();

					PrefabsEditor::editor->_main_panel->setButtonsActivity();
					PrefabsEditor::editor->_main_panel->setTooltips();

					PrefabsEditor::editor->_animation_panel->loadStatsValues();
					PrefabsEditor::editor->_animation_panel->setButtonsActivity();
					PrefabsEditor::editor->_animation_panel->setTooltips();

				}
				
		};

		
	}

	MainPanel::~MainPanel() {
		
	}

	bool MainPanel::edited() {

		std::shared_ptr<Prefabs::GameObject> object = editor->_object.lock();

		if (!object)
			return false;

		if (WStringToObjectType(_type->getText()) == ObjectType::None)
			return false;

		// name
		if (object->_name != _name->getText())
			return true;

		// object type
		if (ObjectTypeToWString(object->_type) != _type->getText())
			return true;

		return false;
	}

	void MainPanel::setButtonsActivity() {

		if (
			!editor ||
			!editor->_main_panel ||
			editor->_palette->_slots->_selectedSlotId < 0 ||
			WStringToObjectType(_type->getText()) == ObjectType::None ||
			!edited()
			) {
			_save_prefab->setActive(false);
		}
		else {
			_save_prefab->setActive(true);
		}

		if (
			!editor ||
			!editor->_main_panel ||
			WStringToObjectType(_type->getText()) == ObjectType::None
			) {

			_add_prefab->setActive(false);
		}
		else {
			_add_prefab->setActive(true);
		}

		if(!editor || !editor->_palette || editor->_palette->_slots->_selectedSlotId < 0) {
			_remove_prefab->setActive(false);
		}
		else {
			_remove_prefab->setActive(true);
		}

	}

	void MainPanel::setTooltips() {
		if (_save_prefab->_isActive) {
			_save_prefab->setTooltip(256, L"Save prefab", L"Saves the current prefab");
		}
		else if (
			!editor->_object.expired() &&
			editor->_palette->_slots->_selectedSlotId >= 0 &&
			!edited()
			) {
			_save_prefab->setTooltip(256, L"Cannot Save Prefab", L"There are no changes to save");
		}
		else {
			std::wstring tooltipTitle = L"Cannot Save Prefab";
			std::wstring tooltipDesc = L"Please check that:\n";

			if (!editor->_main_panel || editor->_object.expired() || editor->_palette->_slots->_selectedSlotId < 0)
				tooltipDesc += L"- A Prefab is selected from the Palette\n";

			if (!editor->_main_panel || editor->_main_panel->_name->getText().empty())
				tooltipDesc += L"-The Name is not empty\n";

			if (!editor->_main_panel || WStringToObjectType(editor->_main_panel->_type->getText()) == ObjectType::None)
				tooltipDesc += L"-The Type is valid\n";

			tooltipDesc.pop_back(); // remove last newline character
			_save_prefab->setTooltip(256, tooltipTitle, tooltipDesc);
		}
		
		if (_add_prefab->_isActive) {
			_add_prefab->setTooltip(256, L"Add prefab", L"Adds the current object as a new prefab");
		}
		else {
			std::wstring tooltipTitle = L"Cannot Add Prefab";
			std::wstring tooltipDesc = L"Please check that:\n";

			if (!editor->_main_panel || editor->_main_panel->_name->getText().empty())
				tooltipDesc += L"-The Name is not empty\n";

			if (!editor->_main_panel || WStringToObjectType(editor->_main_panel->_type->getText()) == ObjectType::None)
				tooltipDesc += L"-The Type is valid\n";

			tooltipDesc.pop_back(); // remove last newline character
			_add_prefab->setTooltip(256, tooltipTitle, tooltipDesc);
		}

		if (_remove_prefab->_isActive) {
			_remove_prefab->setTooltip(256, L"Remove prefab", L"Removes the current prefab and all its instances from the map");
		}
		else {
			_remove_prefab->setTooltip(256, L"Cannot Remove Prefab", L"Please select an Prefab from the Palette");

		}

	}

	void MainPanel::cursorHover() {
		Components::Panel::cursorHover();

		_name->cursorHover();
		_type->cursorHover();

		_save_prefab->cursorHover();
		_add_prefab->cursorHover();
		_remove_prefab->cursorHover();

	}

	void MainPanel::handleEvent(const sf::Event& event) {
		Components::Panel::handleEvent(event);

		_name->handleEvent(event);
		_type->handleEvent(event);

		_save_prefab->handleEvent(event);
		_add_prefab->handleEvent(event);
		_remove_prefab->handleEvent(event);
	}

	void MainPanel::update() {
		Components::Panel::update();

		_name->update();
		_type->update();

		_save_prefab->update();
		_add_prefab->update();
		_remove_prefab->update();
	}

	void MainPanel::draw() {
		Components::Panel::draw();

		Anubis::render_window->draw(*_nameText);
		_name->draw();

		Anubis::render_window->draw(*_typeText);
		_type->draw();

		_save_prefab->draw();
		_add_prefab->draw();
		_remove_prefab->draw();


	}
}