#include "Game.h"
#include <iostream>
#include <numbers>

// float GetMagnitude(sf::Vector2f vector)
//{
//   return sqrt(vector.x * vector.x + vector.y * vector.y);
// }
// sf::Vector2f SetMagnitude(sf::Vector2f vector, float magnitude)
//{
//   vector /= GetMagnitude(vector);
//   return vector * magnitude;
// }
// sf::Vector2f AngleToVector(float angle)
//{
//   float radians = angle / (std::numbers::pi * 180) * 10;
//   return sf::Vector2f(cos(radians), sin(radians));
// }
// float dotProduct(sf::Vector2f v1, sf::Vector2f v2)
//{
//   return v1.x * v2.x + v1.y * v2.y;
// }

Game::Game(sf::RenderWindow& game_window) : window(game_window)
{
  srand(time(NULL));
}

Game::~Game() {}

bool Game::init()
{

  map = std::make_unique<Map>(JsonLoader::LoadMapFromJson("../Data/Level/map.json"));
  map->SetSpriteSheet("../Data/Level/spritesheet.png");

  player.init();

  cameraView.setSize(window.getSize().x, window.getSize().y);
  cameraView.setCenter(player.player_sprite.sprite.getPosition());

  return true;
}

void Game::update(float dt)
{
  player.move(dt, *map);

  cameraView.setCenter(player.player_sprite.sprite.getPosition());
}
void Game::render()
{
  window.setView(cameraView);
  for (Layer& layer : std::views::reverse(map->getLayers()))
  {

    for (Tile& tile : layer.GetTiles())
    {
      tile.getSprite().setTextureRect(GetRectForTileId(tile.getId()));

      tile.getSprite().setPosition(
      tile.getX() * map->GetTileSize(),
      tile.getY() * map->GetTileSize()
      );

      if (layer.getName() == "col") // dont render collision layer
        continue;
      window.draw(tile.getSprite());
    }
  }
  window.draw(player.player_sprite.sprite);
}

void Game::mousePressed(sf::Event event, sf::Vector2f mouse_pos)
{
  if (event.mouseButton.button == sf::Mouse::Left)
  {
    sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
    sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos);
    player.replaceWaypoints(worldPos);

  }
}

void Game::keyPressed(sf::Event event)
{
  switch (event.key.code)
  {
    case sf::Keyboard::Left:
      break;
  }
}

sf::IntRect Game::GetRectForTileId(int id)
{
  int tile_size = map->GetTileSize();
  sf::IntRect rect;
  int tiles_per_row = (map->getSpriteSheet()->getSize().x) / tile_size;

  int row = id / tiles_per_row;
  int col = id % tiles_per_row;

  rect.height = tile_size;
  rect.width  = tile_size;
  rect.left   = col * tile_size;
  rect.top    = row * tile_size;
  return rect;
}