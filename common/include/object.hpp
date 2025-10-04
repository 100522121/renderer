#pragma once  // evitar compilar multiple

#include "material.hpp"
#include "vector.hpp"
#include <memory>  // tiene std::shared_ptr, para referencias

// Así evitamos copiar objetos que añade carga. Compartimos los materiales para no tener que hacer
// todas las copias

class Object {
  // clase madre de objeto
public:
  std::shared_ptr<Material> material;  // relacion 1 a 1

  Object(std::shared_ptr<Material> m) : material(std::move(m)) { }
};

class Sphere : public Object {
  // Clase de la esfera, inheritance a object
public:
  render::vector center;  // el centro de la esfera en coords
  double radius;          // mejor que float

  Sphere(render::vector const & cc, double cr, std::shared_ptr<Material> const & cm)
      : Object(cm), center(cc), radius(cr) {
  }  // Usamos Object xq material es un atributo de herencia
};

class Cylinder : public Object {
  // Clase de la cilindro, inheritance a object
public:
  render::vector center;  // el centro de la cilindro en coords
  double radius;          // mejor que float
  render::vector axis;    // El eje

  Cylinder(render::vector const & cc, double cr, std::shared_ptr<Material> const & cm,
           render::vector const & ca)
      : Object(cm), center(cc), radius(cr), axis(ca) {
  }  // Usamos Object xq material es un atributo de herencia
};
