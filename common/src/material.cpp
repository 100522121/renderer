#include "../include/material.hpp"
#include "../include/random.hpp"
#include "../include/ray.hpp"
#include "../include/ray_hit.hpp"
#include "../include/vector.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

using render::vector;

// -------------------- MATTE --------------------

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

bool Matte::scatter(Ray const & r_in, ray_hit const & rec, vector & attenuation,
                    Ray & scattered) const {
  (void) r_in;

  // Difusión aleatoria básica
  auto scatter_direction = rec.normal + random_in_unit_sphere().normalized();

  if (scatter_direction.squared_magnitude() < 1e-8) {
    scatter_direction = rec.normal;
  }

  scattered   = Ray(rec.point, scatter_direction);
  attenuation = reflectance;
  return true;
}

// -------------------- METAL --------------------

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

bool Metal::scatter(Ray const & r_in, ray_hit const & rec, vector & attenuation,
                    Ray & scattered) const {
  vector const reflected = r_in.getDirection().normalized() -
                           2.0 * r_in.getDirection().normalized().dot(rec.normal) * rec.normal;

  // Añadimos un poco de "brillo difuso"
  scattered   = Ray(rec.point, reflected + diffusion * random_in_unit_sphere());
  attenuation = reflectance;

  // ✅ Importante: no apagamos el rayo
  return true;
}

// -------------------- REFRACTIVE --------------------

double Refractive::getRefraction() const {
  return refraction;
}

namespace {

  double reflectance_schlick(double cosine, double ref_idx) {
    auto r0 = (1 - ref_idx) / (1 + ref_idx);
    r0 *= r0;
    return r0 + (1 - r0) * std::pow(1 - cosine, 5);
  }

}  // namespace

bool Refractive::scatter(Ray const & r_in, ray_hit const & rec, vector & attenuation,
                         Ray & scattered) const {
  attenuation                   = vector(1.0, 1.0, 1.0);
  double const refraction_ratio = rec.front_face ? (1.0 / refraction) : refraction;

  vector const unit_direction = r_in.getDirection().normalized();
  double const cos_theta      = std::min((-unit_direction).dot(rec.normal), 1.0);
  double const sin_theta      = std::sqrt(1.0 - cos_theta * cos_theta);

  bool const cannot_refract = refraction_ratio * sin_theta > 1.0;
  vector direction;

  if (cannot_refract or reflectance_schlick(cos_theta, refraction_ratio) > random_double()) {
    direction = unit_direction - 2.0 * unit_direction.dot(rec.normal) * rec.normal;
  } else {
    vector const r_out_perp = refraction_ratio * (unit_direction + cos_theta * rec.normal);
    vector const r_out_parallel =
        -std::sqrt(std::abs(1.0 - r_out_perp.squared_magnitude())) * rec.normal;
    direction = r_out_perp + r_out_parallel;
  }

  scattered = Ray(rec.point, direction);
  return true;
}
