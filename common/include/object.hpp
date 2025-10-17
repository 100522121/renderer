#ifndef OBJECT_HPP_
#define OBJECT_HPP_

#include "material.hpp"
#include "vector.hpp"
#include <cmath>
#include <memory>  // tiene std::shared_ptr, para referencias

// Así evitamos copiar objetos que añade carga. Compartimos los materiales para no tener que hacer
// todas las copias
using render::vector;

class Object {
  // clase madre de objeto
protected:
  vector center;
  double radius;
  std::shared_ptr<Material> material;  // relacion 1 a 1

  Object(vector c, double r, std::shared_ptr<Material> const & m)
      : center(c), radius(r), material(m) { }

public:
  [[nodiscard]] vector getCenter() const;
  [[nodiscard]] double getRadius() const;
};

#endif  // OBJECT_HPP_
