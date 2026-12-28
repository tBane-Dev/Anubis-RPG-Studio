#include "Controls/ButtonWithSprite.hpp"
#include "Theme.hpp"
#include "Time.hpp"
#include "Cursor.hpp"
#include "RenderWindow.hpp"

namespace Controls {

	ButtonWithSprite::ButtonWithSprite(std::shared_ptr<Anubis::Texture> texture, std::shared_ptr<Anubis::Texture> hoverTexture, std::shared_ptr<Anubis::Texture> pressTexture, std::shared_ptr<Anubis::Texture> inactiveTexture, sf::Vector2i position)
		: Button() {

		_texture = texture;
		_hoverTexture = hoverTexture;
		_pressTexture = pressTexture;

		_selectedTexture = nullptr;
		_selectedHoverTexture = nullptr;
		_selectedPressTexture = nullptr;

		_inactiveTexture = (inactiveTexture) ? inactiveTexture : _texture;

		setSize(sf::Vector2i(_texture->_texture->getSize()));
		setPosition(position);

	}

	ButtonWithSprite::ButtonWithSprite(std::shared_ptr<Anubis::Texture> texture, std::shared_ptr<Anubis::Texture> hoverTexture, std::shared_ptr<Anubis::Texture> pressTexture, std::shared_ptr<Anubis::Texture> selectedTexture, std::shared_ptr<Anubis::Texture> selectedHoverTexture, std::shared_ptr<Anubis::Texture> selectedPressTexture, std::shared_ptr<Anubis::Texture> inactiveTexture, sf::Vector2i position)
		: Button() {

		_texture = texture;
		_hoverTexture = hoverTexture;
		_pressTexture = pressTexture;

		_selectedTexture = selectedTexture;
		_selectedHoverTexture = selectedHoverTexture;
		_selectedPressTexture = selectedPressTexture;

		_inactiveTexture = (inactiveTexture) ? inactiveTexture : _texture;

		setSize(sf::Vector2i(_texture->_texture->getSize()));
		setPosition(position);

	}

	ButtonWithSprite::~ButtonWithSprite() {

	}

	void ButtonWithSprite::draw() {

		Button::draw();

		std::shared_ptr<Anubis::Texture> texture;

		if (_isActive) {
			if (_isSelected) {
				switch (_state)
				{
				case ButtonState::Idle:
					texture = _selectedTexture;
					break;
				case ButtonState::Hover:
					texture = _selectedHoverTexture;
					break;
				case ButtonState::Pressed:
					texture = _selectedPressTexture;
					break;
				default:
					texture = _selectedTexture;
					break;
				}
			}
			else {
				// not selected
				switch (_state)
				{
				case ButtonState::Idle:
					texture = _texture;
					break;
				case ButtonState::Hover:
					texture = _hoverTexture;
					break;
				case ButtonState::Pressed:
					texture = _pressTexture;
					break;
				default:
					texture = _texture;
					break;
				}
			}
		}
		else {
			texture = _inactiveTexture;
		}

		if (texture) {
			sf::Sprite sprite(*texture->_texture);
			sprite.setPosition(sf::Vector2f(_rect.position));
			Anubis::render_window->draw(sprite);
		}

	}
}