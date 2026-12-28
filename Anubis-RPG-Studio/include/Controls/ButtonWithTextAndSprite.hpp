#pragma once
#include "Controls/ButtonWithSprite.hpp"

namespace Controls {
	class ButtonWithTextAndSprite : public ButtonWithSprite {
	public:

		std::unique_ptr<sf::Text> _text;

		ButtonWithTextAndSprite(
			std::wstring text,
			std::shared_ptr<Anubis::Texture> texture,
			std::shared_ptr<Anubis::Texture> hoverTexture,
			std::shared_ptr<Anubis::Texture> pressTexture,
			std::shared_ptr<Anubis::Texture> inactiveTexture = nullptr,
			sf::Vector2i position = sf::Vector2i(0, 0)
		);

		ButtonWithTextAndSprite(
			std::wstring text,
			std::shared_ptr<Anubis::Texture> texture,
			std::shared_ptr<Anubis::Texture> hoverTexture,
			std::shared_ptr<Anubis::Texture> pressTexture,
			std::shared_ptr<Anubis::Texture> selectedTexture,
			std::shared_ptr<Anubis::Texture> selectedHoverTexture,
			std::shared_ptr<Anubis::Texture> selectedPressTexture,
			std::shared_ptr<Anubis::Texture> inactiveTexture = nullptr,
			sf::Vector2i position = sf::Vector2i(0, 0)
		);

		~ButtonWithTextAndSprite();

		virtual void setPosition(sf::Vector2i position);
		virtual void draw();

	};

}