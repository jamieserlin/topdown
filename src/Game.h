
#ifndef WHACKAMOLESFML_GAME_H
#define WHACKAMOLESFML_GAME_H
#include "Map.h"
#include "Player.h"
#include "SpriteElement.h"
#include "Tile.h"
#include <SFML/Graphics.hpp>
#include <nlohmann/json.hpp>
#include "Chest.h"
#include "Key.h"

#include "JsonLoader.h"
class Game
{
 public:
  Game(sf::RenderWindow& window);
  ~Game();

  bool init();
  void update(float dt);
  void render();

  void mousePressed(sf::Event event, sf::Vector2f mouse_pos);
  void keyPressed(sf::Event event);

  sf::IntRect GetRectForTileId(int id);

  std::unique_ptr<Map> map;

 private:
  sf::RenderWindow& window;
  sf::View cameraView;

  Player player;

  Chest crossbow_chest;

  Key crossbow;


};

#endif // WHACKAMOLESFML_GAME_H
