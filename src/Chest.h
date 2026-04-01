#pragma once
#include <SFML/Graphics.hpp>
#include "Key.h"
class Chest
{
 public:
  void init(sf::Vector2f position, int id);

  void open();
  bool isOpen() const;

  int keyId = 0;

  sf::FloatRect getBounds() const;

  sf::Vector2f getKeySpawnPosition() const;
  sf::Sprite sprite;
 private:
  int id = 0;
  sf::Texture closed_texture;
  sf::Texture open_texture;


  bool opened = false;
};
