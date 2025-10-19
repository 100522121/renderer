#include "../include/material.hpp"
#include "../include/ray.hpp"
#include "../include/vector.hpp"
#include <algorithm>  // para std::min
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

Ray Refractive::scatter(Ray const & ray_original,
                        vector const & inter_point,
                        vector const & inter_norm) const {
  vector const dir_unit = ray_original.getDirection().normalized();
  vector reflx_dir;

  // Determinar el ángulo de refracción θ
  double const cos_theta = std::min(-dir_unit.dot(inter_norm), 1.0);
  double const sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

  // Índice de refracción corregido (ρ')
  bool const entrando    = (dir_unit.dot(inter_norm) < 0);  // ¿El rayo entra o sale del material?
  double const rho_prime = entrando ? (1.0 / refraction) : refraction;

  // Casos para determinar la dirección de reflexión
  if (rho_prime * sin_theta > 1.0) {
    reflx_dir = dir_unit - 2.0 * dir_unit.dot(inter_norm) * inter_norm;
  } else {
    vector const u = rho_prime * (dir_unit + cos_theta * inter_norm);
    vector const v = -std::sqrt(std::abs(1.0 - u.magnitude() * u.magnitude())) * inter_norm;
    reflx_dir      = u + v;
  }

  // La nueva dirección del rayo es reflx_dir
  return {inter_point, reflx_dir};
}
