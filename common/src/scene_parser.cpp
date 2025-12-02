#include "scene_parser.hpp"
#include "parser_exception.hpp"
#include "scene.hpp"
#include <fstream>
#include <istream>
#include <sstream>
#include <string>

// procesado de linea para reducir lineas de codigo para clang
namespace {

  void process_line(std::string const & line, Scene & my_scene) {
    // Invocada para cada linea. La procesa y llama a añadir_X para añadirlo

    // Si es un string vacío, no hacemos nada
    if (line.empty()) {
      return;
    }

    std::stringstream stream_line(line);  // Para poder sacar con <<
    std::string first_word;
    stream_line >> first_word;  // el 1er elemento antes de ' ' es la primera palabra

    if (first_word == "matte:" or first_word == "metal:" or first_word == "refractive:") {
      // tenemos un material
      my_scene.add_material(stream_line, line, first_word);
    } else if (first_word == "sphere:" or first_word == "cylinder:") {
      // tenemos un objeto
      my_scene.add_object(stream_line, line, first_word);
    } else {
      // Encontramos que la 1a palabra no es ni linea ni objeto: error
      throw unknownEntity(first_word);
    }

    // Ahora vamos a ver si es que sobraban elementos

    std::string more_char;  // Vamos a poner aqui el sig. elemento del string si existe
    if (stream_line >> more_char) {
      std::string key = first_word;  // vamos a sacar el error
      if (!key.empty() and key.back() == ':') {
        key.pop_back();  // quitamos el ':' final para poder dar el error
      }
      throw ExcessiveParameters(key, line, more_char);
    }
  }

}  // anonymous namespace

Scene SceneParser::parse_stream(std::istream & stream) {
  // Método con la funcionalidad general
  // Será al que llamemos para los tests para no usar memoria
  // En un escenario real se´ra el que llame parse_file

  Scene my_scene;    // La escena con los objetos
  std::string line;  // La linea que vamos a ir leyendo

  while (std::getline(stream, line)) {
    process_line(line, my_scene);
  }

  return my_scene;
}

Scene SceneParser::parse_file(std::string const & filename) {
  // Para el caso real en el que hagamos parse de escena desde archivo
  // lo abrimos en 1er lugar
  std::ifstream my_file(filename);

  if (!my_file.is_open()) {
    throw OpenExcep(filename);
  }

  return parse_stream(my_file);  // Llamamos a la función general
}
