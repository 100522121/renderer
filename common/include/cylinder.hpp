#ifndef CYLINDER_HPP_
#define CYLINDER_HPP_

#include "object.hpp"

class Cylinder : public Object {
  // Clase del cilindro, inheritance a object
public:
  // Adaptación de la clase entera para tests objetos
  Cylinder(render::vector const & cc, double cr, render::vector const & ca,
           std::shared_ptr<Material> const & cm);

private:
  render::vector axis;  // El eje, es un vector
};
#endif
