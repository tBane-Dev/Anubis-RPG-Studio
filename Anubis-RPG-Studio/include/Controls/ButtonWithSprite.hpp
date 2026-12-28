#pragma once
#include "Controls/Button.hpp"

namespace Controls {

	class ButtonWithSprite : public Button {
	public:

		std::shared_ptr<Anubis::Texture> _texture;
		std::shared_ptr<Anubis::Texture> _hoverTexture;
		std::shared_ptr<Anubis::Texture> _pressTexture;

		std::shared_ptr<Anubis::Texture> _selectedTexture;
		std::shared_ptr<Anubis::Texture> _selectedHoverTexture;
		std::shared_ptr<Anubis::Texture> _selectedPressTexture;

		std::shared_ptr<Anubis::Texture> _inactiveTexture;

		ButtonWithSprite(
			std::shared_ptr<Anubis::Texture> texture,
			std::shared_ptr<Anubis::Texture> hoverTexture,
			std::shared_ptr<Anubis::Texture> pressTexture,
			std::shared_ptr<Anubis::Texture> inactiveTexture = nullptr,
			sf::Vector2i position = sf::Vector2i(0, 0)
		);

		ButtonWithSprite(
			std::shared_ptr<Anubis::Texture> texture,
			std::shared_ptr<Anubis::Texture> hoverTexture,
			std::shared_ptr<Anubis::Texture> pressTexture,
			std::shared_ptr<Anubis::Texture> selectedTexture,
			std::shared_ptr<Anubis::Texture> selectedHoverTexture,
			std::shared_ptr<Anubis::Texture> selectedPressTexture,
			std::shared_ptr<Anubis::Texture> inactiveTexture = nullptr,
			sf::Vector2i position = sf::Vector2i(0, 0)
		);
		~ButtonWithSprite();

		virtual void draw();

	};

}