#ifndef SPHERE_HPP_
#define SPHERE_HPP_

#include "object.hpp"

class Sphere : public Object {
  // Clase de la esfera, inheritance a object
public:
  Sphere(render::vector const & cc, double cr,
         std::shared_ptr<Material> const & cm);  // Cambio de adaptación para tests objetos
  // Solo getter ahora que están todos los atributos en Object
};

#endif  // SPHERE_HPP_
