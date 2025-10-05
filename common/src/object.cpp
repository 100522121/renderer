// Creado para object para ajustar a los tests

#include "object.hpp"
#include "material.hpp"
#include "vector.hpp"
#include <memory>

Object::Object(render::vector const & cc, double cr, std::shared_ptr<Material> const & cm)
    : material(cm), center(cc), radius(cr) { }  // El constructor

render::vector Object::getCenter() const {
  return center;  // el getter del centro
}

double Object::getRadius() const {
  return radius;  // El getter del radio
}
