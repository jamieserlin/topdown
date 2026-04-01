#pragma once
#include "Layer.h"
#include "Map.h"
#include "SpriteElement.h"
#include <SFML/Graphics.hpp>
#include <deque>
#include <iostream>
class Player
{
 public:
  Player();
  ~Player();
  void init();
  void replaceWaypoints(sf::Vector2f waypoint);
  void move(float dt, Map& map);
  sf::Texture player_texture;
  SpriteElement player_sprite;

  std::deque<sf::Vector2f> waypoints;

  sf::Texture waypoint_texture;
  sf::Sprite waypoint_sprite;
  bool hasWaypoint = false;

  int heldItemId = -1; //-1 empty, 0 crossbow, 1 key

  sf::Texture carriedTexture;
  sf::Sprite carriedSprite;
};
