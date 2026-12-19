#pragma once
#include "Components/Palette/Palette.hpp"

namespace MapEditor {
	class Palette : public Components::Palette {
	public:

		ObjectType _toolsCategory = ObjectType::None;	// category of the current tools

		Palette();
		~Palette();

		virtual void addTools();
		void selectFirstSlot();
		void unselectSlot();
		virtual void loadAll(int index);

		virtual void cursorHover();
		virtual void handleEvent(const sf::Event& event);
		virtual void draw();
	};

}