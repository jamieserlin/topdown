#include "Chest.h"
#include <iostream>
#include "Key.h"

void Chest::init(sf::Vector2f position, int id)
{
  this->id = id;

  closed_texture.loadFromFile("../Data/Images/chest_closed.png");
  open_texture.loadFromFile("../Data/Images/chest_open.png");

  sprite.setTexture(closed_texture);
  sprite.setPosition(position);
  sprite.setOrigin(
    sprite.getLocalBounds().width / 2.f, sprite.getLocalBounds().height / 2.f);
  sprite.setScale(8, 8);
}

void Chest::open()
{
  opened = true;
  sprite.setTexture(open_texture);


  //Key key;
  //std::cout << sprite.getPosition().x << " " << sprite.getPosition().y
  //          << std::endl;
  //key.init(sprite.getPosition(), id);
}

bool Chest::isOpen() const
{
  return opened;
}

sf::FloatRect Chest::getBounds() const
{
  return sprite.getGlobalBounds();
}
