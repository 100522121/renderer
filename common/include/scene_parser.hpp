#pragma once
#include "scene.hpp"
#include <string>

class SceneParser {
public:
  static Scene parse(std::string const & filename);
};
