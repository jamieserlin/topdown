#pragma once
#include <SFML/Graphics.hpp>
class SpriteElement
{
 public:
  SpriteElement();
  ~SpriteElement();

  sf::Sprite sprite;
  bool will_render = true;
  void init(
    sf::Texture& texture, sf::Vector2f position, sf::Vector2f scale,
    bool centered_origin);
};
