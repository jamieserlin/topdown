#pragma once
#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include "Map.h"
#include "nlohmann/json.hpp"
#include <stdexcept>

class JsonLoader
{
 public:
	static nlohmann::json loadJson(const std::string& filePath);
	static Map LoadMapFromJson(std::string path);
};
