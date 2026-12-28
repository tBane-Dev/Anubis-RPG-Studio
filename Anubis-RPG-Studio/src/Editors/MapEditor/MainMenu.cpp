#include "Editors/MapEditor/MainMenu.hpp"
#include "Components/MainMenu/MenuButton.hpp"
#include "Editors/ModelsEditor/Editor.hpp"
#include "Editors/PrefabsEditor/Editor.hpp"
#include "Editors/BuildingsEditor/Editor.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "WindowsManager.hpp"
#include "Windows/FileDialog/FileDialog.hpp"
#include "Windows/ConfirmDialog.hpp"
#include "DebugLog.hpp"

#include "Loader.hpp"
#include "BinaryWriter.hpp"
#include "BinaryReader.hpp"
#include <fstream>

#include "Editors/MapEditor/Editor.hpp"
#include "Editors/MapEditor/Map/Map.hpp"
#include "History.hpp"

#include "GUIManager.hpp"

namespace MapEditor {

	void saveTheObjectsCount(std::ofstream& file) {
		BinaryWriter writer(file);

		int32_t modelsCount = 0;
		for (auto& model : Anubis::models_manager->_models)
			if (model) modelsCount++;

		writer.write_int32(modelsCount);

		int32_t prefabsCount = 0;
		for (auto& prefab : Anubis::prefabs_manager->_prefabs) {
			if (!prefab)
				continue;
			if (prefab->_type == ObjectType::Monster || prefab->_type == ObjectType::Nature) {
				prefabsCount++;
			}
		}
		writer.write_int32(prefabsCount);

		writer.write_int32((int32_t)MapEditor::editor->_map->_chunks.size());

		int32_t gameObjectsCount = 0;
		for (auto& chunk : MapEditor::editor->_map->_chunks) {
			for (auto& object : chunk->_gameObjectsOnMap) {

				if (!object)
					continue;

				if (object->_type == ObjectType::None ||
					object->_type == ObjectType::Nature ||
					object->_type == ObjectType::Monster) {
					gameObjectsCount++;
				}
			}
		}

		writer.write_int32(gameObjectsCount);
	}

	MainMenu::MainMenu() : Components::MainMenu() {
		_file = std::make_shared<Components::MenuButton>(std::make_shared<Components::MainMenu>(*this), L"File");
		_edit = std::make_shared<Components::MenuButton>(std::make_shared<Components::MainMenu>(*this), L"Edit");
		_render = std::make_shared<Components::MenuButton>(std::make_shared<Components::MainMenu>(*this), L"Render");
		_tools = std::make_shared<Components::MenuButton>(std::make_shared<Components::MainMenu>(*this), L"Tools");
		_settings = std::make_shared<Components::MenuButton>(std::make_shared<Components::MainMenu>(*this), L"Settings");

		_menu_boxes.push_back(_file);
		_menu_boxes.push_back(_edit);
		_menu_boxes.push_back(_render);
		_menu_boxes.push_back(_tools);
		_menu_boxes.push_back(_settings);

		for (auto& mb : _menu_boxes) {
			mb->_onclick_func = [this, mb]() {
				hideMenu();
				openMenuButton(mb);
				};
		}

		// FILE

		_file_new_project = std::make_shared<Controls::OptionWithIcon>(
			L"New project",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"),
			L"Ctrl+N"
		);

		_file_open_project = std::make_shared<Controls::OptionWithIcon>(
			L"Open project",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\open_project.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\open_project.png"),
			L"Ctrl+O"
		);

		_file_open_project->_onclick_func = [this]() {
			closeMenu();
			std::shared_ptr<FileDialog> load_window = std::make_shared<FileDialog>(L"Open Project", L"Open");
			std::function<void()> load_function = [load_window]() {
				const std::filesystem::path path = load_window->getPathFile();
				if (std::filesystem::exists(path)) {
					try {
						std::ifstream file(path, std::ios::binary);
						if (!file) {
							DebugError(L"Cant Open File: " + path.wstring());
							return;
						}

						file.exceptions(std::ios::failbit | std::ios::badbit);

						MapEditor::editor->_scene = std::make_shared<Anubis::Scene>();
						MapEditor::editor->_scene->initializeModel3DShaders();

						std::shared_ptr<Anubis::Loader> loader = std::make_shared<Anubis::Loader>(file);
						Anubis::models_manager->loadFromProject(file, loader);
						Anubis::prefabs_manager->loadFromProject(file, loader);
						MapEditor::editor->_map->loadFromProject(file, loader);
						MapEditor::editor->_game_objects->loadFromProject(file, loader);
						loader->end();

						Main::windows_manager->pop_back();
					}
					catch (const std::exception& e) {
						std::string msg = e.what();
						DebugError(L"Incorrect data: " + std::wstring(msg.begin(), msg.end()));
					}
				}

				history = std::make_shared<History>();
				MapEditor::editor->_palette->_slots->updateObjects();
			};

			load_window->setFunction(load_function);
			Main::windows_manager->push_back(load_window);
			};

		_file_save_project = std::make_shared<Controls::OptionWithIcon>(
			L"Save project",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\save_project.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\save_project.png"),
			L"Ctrl+S"
		);

		_file_save_project->_onclick_func = [this]() {
			closeMenu();
			std::shared_ptr<FileDialog> save_window = std::make_shared<FileDialog>(L"Save Project", L"Save");
			std::function<void()> save_function = [save_window]() {

				std::function<void()> f = [save_window]() {
					std::ofstream file;
					file.open(save_window->getPathFile(), std::ios::out | std::ios::trunc | std::ios::binary);
					saveTheObjectsCount(file);
					Anubis::models_manager->saveToProject(file);
					Anubis::prefabs_manager->saveToProject(file);
					MapEditor::editor->_map->saveToProject(file);
					MapEditor::editor->_game_objects->saveToProject(file);
					file.close();
				};

				if (std::filesystem::exists(save_window->getPathFile())) {
					std::shared_ptr<ConfirmDialog> confirm_dialog = std::make_shared<ConfirmDialog>(L"Overwrite file", L"File already exists. Do you want to\nreplace it?");
					sf::Vector2i wpos = save_window->getPosition();
					sf::Vector2i wsize = save_window->getSize();
					sf::Vector2i csize = confirm_dialog->getSize();
					confirm_dialog->setPosition(wpos + (wsize - csize) / 2);
					confirm_dialog->_confirmButton->_onclick_func = [f]() {
						f();
						Main::windows_manager->pop_back();
						Main::windows_manager->pop_back();
						};
					Main::windows_manager->push_back(confirm_dialog);
				}
				else {
					f();
					Main::windows_manager->pop_back();
				}
			};
			save_window->setFunction(save_function);
			Main::windows_manager->push_back(save_window);
		};

		_file_exit = std::make_shared<Controls::OptionWithIcon>(
			L"Exit",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\exit.png"), // TO-DO
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\exit.png"),  // TO-DO
			L"Esc"
		);

		_file_exit->_onclick_func = []() {
			std::shared_ptr<ConfirmDialog> confirm_dialog = std::make_shared<ConfirmDialog>(L"Exit", L"Are you sure you want to exit?");
			sf::Vector2i wSize = sf::Vector2i(Anubis::render_window->getSize());
			sf::Vector2i cSize = confirm_dialog->getSize();
			confirm_dialog->setPosition((wSize - cSize) / 2);
			confirm_dialog->_confirmButton->_onclick_func = []() {
				exit(0);
				};

			Main::windows_manager->push_back(confirm_dialog);
		};


		_file->addOption(_file_new_project);
		_file->addOption(_file_open_project);
		_file->addOption(_file_save_project);
		_file->addOption(_file_exit);

		// EDIT

		_undo = std::make_shared<Controls::OptionWithIcon>(
			L"Undo",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"),
			L"Ctrl+Z"
		);

		_undo->_onclick_func = [this]() {
			history->undo();
			};

		_redo = std::make_shared<Controls::OptionWithIcon>(
			L"Redo",
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"),
			Anubis::textures_manager->getTexture(L"assets\\tex\\main_menu\\new_project.png"),
			L"Ctrl+Y"
		);

		_redo->_onclick_func = [this]() {
			history->redo();
			};

		_edit->addOption(_undo);
		_edit->addOption(_redo);

		// RENDER

		_render_chunks_info = std::make_shared<Controls::OptionWithCheckbox>(L"Chunks info", Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked_hover.png"));
		_render_chunks_info->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\checked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\checked_hover.png"));

		_render_sprites_outline = std::make_shared<Controls::OptionWithCheckbox>(L"Sprites outline", Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked_hover.png"));
		_render_sprites_outline->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\checked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\checked_hover.png"));

		_render_colliders = std::make_shared<Controls::OptionWithCheckbox>(L"Colliders", Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked_hover.png"));
		_render_colliders->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\checked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\checked_hover.png"));

		_render_paths = std::make_shared<Controls::OptionWithCheckbox>(L"Paths", Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked_hover.png"));
		_render_paths->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\checked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\checked_hover.png"));

		_render_meshes = std::make_shared<Controls::OptionWithCheckbox>(L"Meshes", Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked_hover.png"));
		_render_meshes->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\checked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\checked_hover.png"));

		_render->addOption(_render_chunks_info);
		_render->addOption(_render_sprites_outline);
		_render->addOption(_render_colliders);
		_render->addOption(_render_paths);
		_render->addOption(_render_meshes);

		// TOOLS

		_tool_palette = std::make_shared<Controls::OptionWithCheckbox>(L"Palette", Anubis::textures_manager->getTexture(L"assets\\tex\\checked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\checked_hover.png"));
		_tool_palette->addValue(Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked.png"), Anubis::textures_manager->getTexture(L"assets\\tex\\unchecked_hover.png"));

		_tool_models_editor = std::make_shared<Controls::OptionWithIcon>(
			L"Models editor",
			nullptr,
			nullptr
		);
		_tool_models_editor->_onclick_func = [this]() {
			if (ModelsEditor::editor == nullptr) {
				closeMenu();
				Anubis::sounds_manager->clear();
				ModelsEditor::editor = std::make_shared<ModelsEditor::Editor>();
				ModelsEditor::editor->create();
				Main::editor_manager->push_back(ModelsEditor::editor);
			}
			};

		_tool_prefabs_editor = std::make_shared<Controls::OptionWithIcon>(
			L"Prefabs editor",
			nullptr,
			nullptr
		);
		_tool_prefabs_editor->_onclick_func = [this]() {
			if (PrefabsEditor::editor == nullptr) {
				closeMenu();
				Anubis::sounds_manager->clear();
				PrefabsEditor::editor = std::make_shared<PrefabsEditor::Editor>();
				PrefabsEditor::editor->create();
				Main::editor_manager->push_back(PrefabsEditor::editor);
			}
			};

		_tool_buildings_editor = std::make_shared<Controls::OptionWithIcon>(
			L"Buildings editor",
			nullptr,
			nullptr
		);
		_tool_buildings_editor->_onclick_func = [this]() {
			if (BuildingsEditor::editor == nullptr) {
				closeMenu();
				Anubis::sounds_manager->clear();
				BuildingsEditor::editor = std::make_shared<BuildingsEditor::Editor>();
				BuildingsEditor::editor->create();
				Main::editor_manager->push_back(BuildingsEditor::editor);
			}
			};

		_tool_quests_editor = std::make_shared<Controls::OptionWithIcon>(
			L"Quests editor",
			nullptr,
			nullptr
		);
		_tool_quests_editor->_onclick_func = [this]() {
			if (QuestsEditor::editor == nullptr) {
				closeMenu();
				Anubis::sounds_manager->clear();
				QuestsEditor::editor = std::make_shared<QuestsEditor::Editor>();
				QuestsEditor::editor->create();
				Main::editor_manager->push_back(QuestsEditor::editor);
			}
			};

		_tools->addOption(_tool_palette);
		_tools->addOption(_tool_models_editor);
		_tools->addOption(_tool_prefabs_editor);
		_tools->addOption(_tool_buildings_editor);	
		_tools->addOption(_tool_quests_editor);

		// POSITIONING

		setPosition(sf::Vector2i(0, 0));
	}

	MainMenu::~MainMenu() {

	}

	void MainMenu::handleEvent(const sf::Event& event) {



		if (const auto* kp = event.getIf<sf::Event::KeyPressed>(); kp) {
			if (kp->code == sf::Keyboard::Key::B) {
				_tool_palette->_checkbox->_value = (_tool_palette->_checkbox->_value == 0) ? 1 : 0;
				return;
			}

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl) && kp->code == sf::Keyboard::Key::Z) {
				_undo->click();
				Anubis::GUI_manager->Shortcut_Key = sf::Keyboard::Key::Z;
				return;
			}

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl) && kp->code == sf::Keyboard::Key::Y) {
				_redo->click();
				Anubis::GUI_manager->Shortcut_Key = sf::Keyboard::Key::Y;
				return;
			}

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl) && kp->code == sf::Keyboard::Key::S) {
				_file_save_project->click();
				Anubis::GUI_manager->Shortcut_Key = sf::Keyboard::Key::S;
				return;

			}
			
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl) && kp->code == sf::Keyboard::Key::O) {
				_file_open_project->click();
				Anubis::GUI_manager->Shortcut_Key = sf::Keyboard::Key::O;
				return;
			}

			if (kp->code == sf::Keyboard::Key::Escape) {
				_file_exit->click();
			}
		}

		Components::MainMenu::handleEvent(event);

	}

	void MainMenu::update() {

		_undo->_isActive = history->canUndo();
		_redo->_isActive = history->canRedo();

		Components::MainMenu::update();
	}
}