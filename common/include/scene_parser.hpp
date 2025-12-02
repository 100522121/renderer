#ifndef SCENE_PARSER_HPP_
#define SCENE_PARSER_HPP_

#include "scene.hpp"
#include <istream>
#include <string>

class SceneParser {
public:
  static Scene parse_file(std::string const & filename);  // Parse para fichero
  static Scene parse_stream(std::istream & stream);       // Parse para tests
  // Esta segunda función es necesaria para que los test no dependan de memoria
  // Lo que haremos será pasar un istream para operar con stream de string
};

#endif
