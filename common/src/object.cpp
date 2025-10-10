#include "../include/object.hpp"
#include "../include/vector.hpp"
#include <cmath>

using render::vector;

vector Object::getCenter() const {  // Getters
  return center;
}

double Object::getRadius() const {
  return radius;
}
