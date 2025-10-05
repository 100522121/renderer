#ifndef SCENE_PARSER_HPP_
#define SCENE_PARSER_HPP_

#include "scene.hpp"
#include <string>

class SceneParser {
public:
  static Scene parse(std::string const & filename);
};

#endif
