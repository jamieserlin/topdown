#include "Tile.h"

Tile::Tile(int id, int x, int y, std::shared_ptr<sf::Texture> tex) :
  id(id), x(x*4), y(y*4), texture(tex)
{
  sprite = std::make_unique<sf::Sprite>();
  sprite->setTexture(*tex);
  sprite->setScale(4.0f, 4.0f);
}

sf::FloatRect Tile::getGlobalBounds(int tileSize)
{
  sprite->setPosition(x * tileSize, y * tileSize);
  return sprite->getGlobalBounds();
}
