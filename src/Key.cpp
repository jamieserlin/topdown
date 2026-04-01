#include "Key.h"
#include <iostream>
void Key::init(sf::Vector2f position, int id)
{
  this->id = id;
  switch (id)
  {
    case 0:
      if (!texture.loadFromFile("../Data/Images/crossbow.png"))
      {
        std::cout << "Failed to load key texture!" << std::endl;
      }
      break;
    case 1:
      texture.loadFromFile("../Data/Images/key.png");
      break;
  }
  sprite.setTexture(texture);
  sprite.setPosition(position);
  sprite.setOrigin(
    sprite.getLocalBounds().width / 2.f, sprite.getLocalBounds().height / 2.f);
  sprite.setScale(4, 4);
}