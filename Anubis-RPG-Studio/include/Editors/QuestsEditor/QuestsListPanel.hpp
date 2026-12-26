#pragma once
#include "Components/ListPanel.hpp"

namespace QuestsEditor {
	class QuestsListPanel : public Components::ListPanel {
	public:

		QuestsListPanel(sf::Vector2i margin);
		~QuestsListPanel();
		
		virtual void loadList();

	};

}