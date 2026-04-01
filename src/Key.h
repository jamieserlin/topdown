#pragma once
#include <SFML/Graphics.hpp>
class Key
{
 public:
  void init(sf::Vector2f position, int id);


  void getId(int id) { this->id = id; };
  sf::Texture texture;
  sf::Sprite sprite;
  int id = 0;
 private:



};
