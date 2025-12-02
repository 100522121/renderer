#include "../include/material.hpp"
#include "../include/random.hpp"
#include "../include/ray.hpp"
#include "../include/ray_hit.hpp"
#include "../include/vector.hpp"
#include <algorithm>
#include <cmath>

using render::vector;

// ---------- MATTE ----------
vector Matte::getReflectance() const noexcept { return reflectance; }

void Matte::setReflectance(const vector& refl) noexcept {
  reflectance = {
      std::clamp(refl.getX(), 0.0, 1.0),
      std::clamp(refl.getY(), 0.0, 1.0),
      std::clamp(refl.getZ(), 0.0, 1.0)};
}

bool Matte::scatter(const Ray&, const ray_hit& rec, vector& attenuation,
                    Ray& scattered) const noexcept {
  auto scatter_dir = rec.normal + random_in_unit_sphere().normalized();
  if (scatter_dir.squared_magnitude() < 1e-8) {
    scatter_dir = rec.normal;
  }
  scattered = Ray(rec.point, scatter_dir);
  attenuation = reflectance;
  return true;
}

// ---------- METAL ----------
vector Metal::getReflectance() const noexcept { return reflectance; }
double Metal::getDiffusion() const noexcept { return diffusion; }

void Metal::setReflectance(const vector& refl) noexcept {
  reflectance = {
      std::clamp(refl.getX(), 0.0, 1.0),
      std::clamp(refl.getY(), 0.0, 1.0),
      std::clamp(refl.getZ(), 0.0, 1.0)};
}

bool Metal::scatter(const Ray& r_in, const ray_hit& rec, vector& attenuation,
                    Ray& scattered) const noexcept {
  const vector unit_dir = r_in.getDirection().normalized();
  const vector reflected = unit_dir - 2.0 * unit_dir.dot(rec.normal) * rec.normal;
  scattered = Ray(rec.point, reflected + diffusion * random_in_unit_sphere());
  attenuation = reflectance;
  return true;
}

// ---------- REFRACTIVE ----------
double Refractive::getRefraction() const noexcept { return refraction; }

namespace {
inline double reflectance_schlick(double cosine, double ref_idx) noexcept {
  const double r0 = ((1 - ref_idx) / (1 + ref_idx));
  const double r0_sq = r0 * r0;
  return r0_sq + (1 - r0_sq) * std::pow(1 - cosine, 5);
}
}  // namespace

bool Refractive::scatter(const Ray& r_in, const ray_hit& rec, vector& attenuation,
                         Ray& scattered) const noexcept {
  attenuation = {1.0, 1.0, 1.0};
  const double ref_ratio = rec.front_face ? (1.0 / refraction) : refraction;
  const vector unit_dir = r_in.getDirection().normalized();

  const double cos_theta = std::min((-unit_dir).dot(rec.normal), 1.0);
  const double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

  const bool cannot_refract = ref_ratio * sin_theta > 1.0;
  vector direction;

  if (cannot_refract or
      reflectance_schlick(cos_theta, ref_ratio) > random_double()) {
    direction = unit_dir - 2.0 * unit_dir.dot(rec.normal) * rec.normal;
  } else {
    const vector r_out_perp = ref_ratio * (unit_dir + cos_theta * rec.normal);
    const vector r_out_parallel =
        -std::sqrt(std::fabs(1.0 - r_out_perp.squared_magnitude())) * rec.normal;
    direction = r_out_perp + r_out_parallel;
  }

  scattered = Ray(rec.point, direction);
  return true;
}
