#include "../include/material.hpp"
#include <cmath>
#include "../include/vector.hpp"
#include <stdexcept>

using render::vector;

vector Matte::getReflectancia() const {
  return reflectancia;
}

void Matte::setReflectancia(vector refl) {
  if ((refl.getX() >= 0 and refl.getX() <= 1) and
      (refl.getY() >= 0 and refl.getY() <= 1) and
      (refl.getZ() >= 0 and refl.getZ() <= 1))
  {
    reflectancia = refl;
  } else {
    throw std::invalid_argument("El valor debe estar entre 0 y 1");
  }
}

vector Metal::getReflectancia() const {
  return reflectancia;
}

double Metal::getDiffusion() const {
  return diffusion;
}

void Metal::setReflectancia(vector refl) {
  if ((refl.getX() >= 0 and refl.getX() <= 1) and
      (refl.getY() >= 0 and refl.getY() <= 1) and
      (refl.getZ() >= 0 and refl.getZ() <= 1))
  {
    reflectancia = refl;
  } else {
    throw std::invalid_argument("El valor debe estar entre 0 y 1");
  }
}

double Refractive::getRefraction() const {
  return refraction;
}
