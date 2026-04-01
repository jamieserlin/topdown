#include "SpriteElement.h"
SpriteElement::SpriteElement() {}
SpriteElement::~SpriteElement() {}

sf::Sprite sprite;

void SpriteElement::init(
  sf::Texture& texture, sf::Vector2f position, sf::Vector2f scale,
  bool centered_origin)
{
  sprite.setTexture(texture);
  sprite.setScale(scale);
  if (centered_origin)
    sprite.setOrigin(
      sprite.getLocalBounds().width / 2, sprite.getLocalBounds().height / 2);
  sprite.setPosition(position);
}
