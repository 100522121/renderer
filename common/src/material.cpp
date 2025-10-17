#include "../include/material.hpp"
#include "../include/vector.hpp"
#include <cmath>
#include <stdexcept>

using render::vector;

vector Matte::getReflectance() const {
  return reflectance;
}

void Matte::setReflectance(vector refl) {
  if ((refl.getX() >= 0 and refl.getX() <= 1) and
      (refl.getY() >= 0 and refl.getY() <= 1) and
      (refl.getZ() >= 0 and refl.getZ() <= 1))
  {
    reflectance = refl;
  } else {
    throw std::invalid_argument("El valor debe estar entre 0 y 1");
  }
}

vector Metal::getReflectance() const {
  return reflectance;
}

double Metal::getDiffusion() const {
  return diffusion;
}

void Metal::setReflectance(vector refl) {
  if ((refl.getX() >= 0 and refl.getX() <= 1) and
      (refl.getY() >= 0 and refl.getY() <= 1) and
      (refl.getZ() >= 0 and refl.getZ() <= 1))
  {
    reflectance = refl;
  } else {
    throw std::invalid_argument("El valor debe estar entre 0 y 1");
  }
}

double Refractive::getRefraction() const {
  return refraction;
}
