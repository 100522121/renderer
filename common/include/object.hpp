#ifndef OBJECT_HPP_
#define OBJECT_HPP_

#include "material.hpp"
#include "vector.hpp"
#include <memory>  // tiene std::shared_ptr, para referencias

// Así evitamos copiar objetos que añade carga. Compartimos los materiales para no tener que hacer
// todas las copias

class Object {
  // clase madre de objeto
public:
  std::shared_ptr<Material> material;  // relacion 1 a 1

  Object(render::vector const & c, double r, std::shared_ptr<Material> const & m);
  [[nodiscard]] render::vector getCenter() const;
  [[nodiscard]] double getRadius() const;

private:
  render::vector center;  // el centro del objeto en coords
  double radius;          // mejor que float
};

#endif  // OBJECT_HPP_
