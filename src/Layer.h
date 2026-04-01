#pragma once
#include <string>
#include <vector>
#include "Tile.h"
class Layer
{
 public:
  Layer(std::string name, bool collider);

  void AddTile(Tile tile);

  std::string& getName() { return lName; };
  bool HasCollider() { return hasCollider; };
  std::vector<Tile>& GetTiles() { return tiles; };

 private:
  bool hasCollider;
  std::string lName;
  std::vector<Tile> tiles;
};
