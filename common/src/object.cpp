#include "../include/object.hpp"
#include "../include/vector.hpp"
#include "material.hpp"
#include <cmath>
#include <memory>

using render::vector;

vector Object::getCenter() const { return center; }
double Object::getRadius() const { return radius; }
std::shared_ptr<Material> Object::getMaterial() const { return material; }
