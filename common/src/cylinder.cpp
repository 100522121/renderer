#include "../include/cylinder.hpp"
#include "../include/vector.hpp"
#include <cmath>

using render::vector;

vector Cylinder::getAxis() const {
  return axis;
}

double Cylinder::getHeight() const {
  return height;
}

vector Cylinder::getSupVector() const {
  return sup_vector;
}

vector Cylinder::getSupPoint() const {
  return sup_point;
}

vector Cylinder::getInfVector() const {
  return inf_vector;
}

vector Cylinder::getInfPoint() const {
  return inf_point;
}
