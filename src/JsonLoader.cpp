#include "JsonLoader.h"

nlohmann::json JsonLoader::loadJson(const std::string& filePath)
{
  std::ifstream file(filePath);
  if (!file)
  {
    throw std::runtime_error("Could not open file: " + filePath);
  }
  nlohmann::json j;
  file >> j;
  return j;
}
Map JsonLoader::LoadMapFromJson(std::string path)
{
  nlohmann::json j = loadJson(path);

  int tileSize  = j["tileSize"];
  int mapWidth  = j["mapWidth"];
  int mapHeight = j["mapHeight"];

  Map map(tileSize, mapWidth, mapHeight);

  map.SetSpriteSheet("..Data\level\spritesheet.png");

  for (auto& jsonLayer : j.at("layers"))
  {
    std::string name = jsonLayer.at("name").get<std::string>();
    bool collider    = jsonLayer.at("collider").get<bool>();
    Layer layer(name, collider);
    std::cout << collider << std::endl;

    for (auto& jsonTile : jsonLayer.at("tiles"))
    {
      int id = std::stoi(jsonTile.at("id").get<std::string>());
      int x  = jsonTile.at("x").get<int>();
      int y  = jsonTile.at("y").get<int>();

      layer.AddTile(Tile(id, x, y, map.getSpriteSheet()));
    }
    map.AddLayer(std::move(layer));
  }
  return map;
}