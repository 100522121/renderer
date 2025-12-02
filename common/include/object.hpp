#ifndef OBJECT_HPP_
#define OBJECT_HPP_

#include "material.hpp"
#include "ray.hpp"
#include "ray_hit.hpp"
#include "vector.hpp"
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
  virtual ~Object() = default;  // asegurar borrado polimórfico

  [[nodiscard]] vector getCenter() const;
  [[nodiscard]] double getRadius() const;
  [[nodiscard]] std::shared_ptr<Material> getMaterial() const;

  // Arreglo para bug con destructor de clang
  Object(Object const &)             = default;
  Object & operator=(Object const &) = default;
  Object(Object &&)                  = default;
  Object & operator=(Object &&)      = default;

  virtual bool intersect(Ray const & r, double t_min, double t_max, ray_hit & hit) const = 0;
};

#endif  // OBJECT_HPP_
