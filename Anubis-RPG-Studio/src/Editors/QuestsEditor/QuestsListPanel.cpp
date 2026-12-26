#include "Editors/QuestsEditor/QuestsListPanel.hpp"
#include "Editors/QuestsEditor/Editor.hpp"
#include "Editors/QuestsEditor/MainMenu.hpp"
#include "PrefabsManager.hpp"
#include "Theme.hpp"

namespace QuestsEditor {

	QuestsListPanel::QuestsListPanel(sf::Vector2i margin) : Components::ListPanel(margin, sf::Vector2i(420, 600), sf::Vector2i(margin.x, QuestsEditor::editor->_main_menu->getSize().y + margin.y), 10) {
		_title->setString(L"Quests List");
	}

	QuestsListPanel::~QuestsListPanel() {

	}

	void QuestsListPanel::loadList() {
		resetItems();

		for (int i = 0; i < _items.size(); i++) {
			std::shared_ptr<Components::ListPanelItem> item = _items[i];

			item->setName(L"empty quest");
			item->_onclick_func = { };
		}
	}
}
