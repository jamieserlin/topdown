#include "Player.h"
Player::Player() {}
Player::~Player() {}
void Player::init()
{
  player_texture.loadFromFile("../Data/Images/ball.png");
  player_sprite.init(
    player_texture, sf::Vector2f(100, 100), sf::Vector2f(4, 4), true);
  player_sprite.sprite.setPosition(1475, 2975);

  waypoint_texture.loadFromFile("../Data/Images/waypoint.png");
  waypoint_sprite.setTexture(waypoint_texture);
  waypoint_sprite.setScale(2, 2);
}
void Player::replaceWaypoints(sf::Vector2f waypoint)
{
  waypoints.clear();
  waypoints.push_back(waypoint);

  waypoint_sprite.setPosition(waypoint);
  hasWaypoint = true;
}
void Player::move(float dt, Map& map)
{
  //std::cout << player_sprite.sprite.getPosition().x << " "
  //          << player_sprite.sprite.getPosition().y << std::endl;

  if (!waypoints.empty())
  {
    sf::Vector2f direction = waypoints[0] - player_sprite.sprite.getPosition();
    float distance =
      sqrt(direction.x * direction.x + direction.y * direction.y);
    float speed = 200.0f; // pixels per second

    if (distance != 0)
      direction /= distance; // normalize

    sf::FloatRect nextPlayerBounds = player_sprite.sprite.getGlobalBounds();
    nextPlayerBounds.left += direction.x * speed * dt;
    nextPlayerBounds.top += direction.y * speed * dt;

    for (Layer& layer : map.getLayers())
    {
      if (!layer.HasCollider())
        continue;
      for (Tile& tile : layer.GetTiles())
      {
        //std::cout << "Player: " << nextPlayerBounds.left << ","
        //          << nextPlayerBounds.top << " " << nextPlayerBounds.width
        //          << "x" << nextPlayerBounds.height << std::endl;
        //auto tileBounds = tile.getGlobalBounds(map.GetTileSize());
        //std::cout << "Tile: " << tileBounds.left << "," << tileBounds.top << " "
        //          << tileBounds.width << "x" << tileBounds.height << std::endl;


        if (nextPlayerBounds.intersects(
              tile.getGlobalBounds(map.GetTileSize())))
        {
          std::cout << "Collision!"<< std::endl;
          hasWaypoint = false;
          // Collision detected, prevent movement
          return;
        }
      }
    }

    if (distance < speed * dt)
    {
      // snap to waypoint
      player_sprite.sprite.setPosition(waypoints[0]);
      waypoints.pop_front();
      hasWaypoint = false;
    }
    else
    {
      player_sprite.sprite.move(direction * speed * dt);
    }
  }
}
