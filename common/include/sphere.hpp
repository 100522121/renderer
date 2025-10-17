#ifndef SPHERE_HPP_
#define SPHERE_HPP_

#include "material.hpp"
#include "object.hpp"
#include "vector.hpp"
#include <cmath>

using render::vector;

class Sphere : public Object {
  // Clase de la esfera, inheritance a object
public:
  Sphere(vector const & c, double r, std::shared_ptr<Material> const & m) : Object{c, r, m} { }
};

#endif  // SPHERE_HPP_
