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

  //chest.init(sf::Vector2f(900, 1400), 0); // crossbow chest

  crossbow_chest.init(sf::Vector2f(1500, 2600), 0); // test chest

  cameraView.setSize(window.getSize().x, window.getSize().y);
  cameraView.setCenter(player.player_sprite.sprite.getPosition());

  return true;
}

void Game::update(float dt)
{
  player.move(dt, *map);

  cameraView.setCenter(player.player_sprite.sprite.getPosition());

  if (player.heldItemId != -1)
  {
    sf::Vector2f pos = player.player_sprite.sprite.getPosition();
    player.carriedSprite.setPosition(pos.x, pos.y - 64);
  }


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
        tile.getX() * map->GetTileSize(), tile.getY() * map->GetTileSize());

      if (layer.getName() == "col")
        continue;

      window.draw(tile.getSprite());
    }
  }

  window.draw(crossbow_chest.sprite);

  if (crossbow_chest.isOpen())
    window.draw(crossbow.sprite);

  window.draw(player.player_sprite.sprite);

  if (player.heldItemId != -1)
    window.draw(player.carriedSprite);

  window.draw(player.waypoint_sprite);
}

void Game::mousePressed(sf::Event event, sf::Vector2f mouse_pos)
{
  if (event.mouseButton.button != sf::Mouse::Left)
    return;

  sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
  sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos);

  // click crossbow chest
  if (crossbow_chest.getBounds().contains(worldPos))
  {
    if (!crossbow_chest.isOpen())
    {
      crossbow_chest.open();

      crossbow.init(
        crossbow_chest.sprite.getPosition() + sf::Vector2f(0, -64), 0);
    }
  }

 //pickup crossbow
  if (
    crossbow_chest.isOpen() &&
    crossbow.sprite.getGlobalBounds().contains(worldPos))
  {
    if (player.heldItemId == -1) // only if empty
    {
      std::cout << "Picked up crossbow\n";

      player.heldItemId = crossbow.id;
      player.carriedTexture = crossbow.texture;
      player.carriedSprite.setTexture(player.carriedTexture);
      player.carriedSprite.setOrigin(
        player.carriedSprite.getLocalBounds().width / 2.f,
        player.carriedSprite.getLocalBounds().height / 2.f);

      player.carriedSprite.setScale(4, 4);

      // remove from world
      crossbow.sprite.setPosition(-1000, -1000);
    }

  }

  //move player
  player.replaceWaypoints(worldPos);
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