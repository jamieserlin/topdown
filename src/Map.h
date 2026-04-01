#pragma once
#include "Layer.h"
#include <SFML/Graphics.hpp>
#include <locale>
#include <vector>

class Map
{
 public:
  Map() = default;
  Map(int tileSize, int width, int height);
  void AddLayer(Layer layer);

  std::vector<Layer>& getLayers() { return layers; };
  int GetTileSize() { return tileSize; };
  int GetMapWidth() { return mapWidth; };
  int GetMapHeight() { return mapHeight; };


  std::shared_ptr<sf::Texture>& getSpriteSheet() { return spritesheet; };

  void SetSpriteSheet(std::string path) { spritesheet->loadFromFile(path); };


  int tileSize;
  int mapWidth;
  int mapHeight;

  std::shared_ptr<sf::Texture> spritesheet;
 private:


  std::vector<Layer> layers;

};