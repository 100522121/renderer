#ifndef SCENE_HPP_
#define SCENE_HPP_

#include "material.hpp"
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "object.hpp"

class Scene {
  // Una escena tiene objetos + materiales
public:
  std::vector<std::unique_ptr<Object>> objects;
  // Un vector de punteros únicos a objetos -> no tiene sentido tener 2 esferas iguales, en mismas
  // coords

  std::map<std::string, std::shared_ptr<Material>> materials;
  // Un mapa (como un diccionario de python) de <nombre, puntero material> para poder ver repetidos
  // rápido

  // Añadimos la declaración correcta para la función add_material
  void add_material(std::stringstream & stream_line, std::string const & line,
                    std::string const & material);

  void add_object(std::stringstream & stream_line, std::string const & line,
                  std::string const & object_type);
};

#endif
