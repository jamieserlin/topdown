#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
class Tile
{
 public:
  Tile(int id, int x, int y, std::shared_ptr<sf::Texture> tex);


  int getId() { return id; };
  int getX() { return x; };
  int getY() { return y; };
  sf::Sprite& getSprite() { return *sprite; };
  sf::FloatRect getGlobalBounds(int tileSize);

 private:
  std::unique_ptr<sf::Sprite> sprite;
  std::shared_ptr<sf::Texture> texture;
  int id;
  int x;
  int y;
};
