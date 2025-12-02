#ifndef MATERIAL_HPP_
#define MATERIAL_HPP_

#include "ray.hpp"
#include "ray_hit.hpp"
#include "vector.hpp"

using render::vector;
struct ray_hit;

class Material {
public:
  Material() = default;
  Material(const Material&) = default;
  Material(Material&&) noexcept = default;
  Material& operator=(const Material&) = default;
  Material& operator=(Material&&) noexcept = default;
  virtual ~Material() = default;

  [[nodiscard]] virtual bool scatter(const Ray& r_in,
                                     const ray_hit& rec,
                                     vector& attenuation,
                                     Ray& scattered) const noexcept = 0;
};

// ---------------- Matte ----------------
class Matte final : public Material {
private:
  vector reflectance;

public:
  explicit Matte(const vector& refl) noexcept : reflectance(refl) {}

  void setReflectance(const vector& refl) noexcept;
  [[nodiscard]] vector getReflectance() const noexcept;

  [[nodiscard]] bool scatter(const Ray& r_in,
                             const ray_hit& rec,
                             vector& attenuation,
                             Ray& scattered) const noexcept override;
};

// ---------------- Metal ----------------
class Metal final : public Material {
private:
  vector reflectance;
  double diffusion;

public:
  Metal(const vector& refl, double diff) noexcept
      : reflectance(refl), diffusion(diff) {}

  void setReflectance(const vector& refl) noexcept;
  [[nodiscard]] vector getReflectance() const noexcept;
  [[nodiscard]] double getDiffusion() const noexcept;

  [[nodiscard]] bool scatter(const Ray& r_in,
                             const ray_hit& rec,
                             vector& attenuation,
                             Ray& scattered) const noexcept override;
};

// ---------------- Refractive ----------------
class Refractive final : public Material {
private:
  double refraction;

public:
  explicit Refractive(double refract) noexcept : refraction(refract) {}

  [[nodiscard]] double getRefraction() const noexcept;

  [[nodiscard]] bool scatter(const Ray& r_in,
                             const ray_hit& rec,
                             vector& attenuation,
                             Ray& scattered) const noexcept override;
};

#endif  // MATERIAL_HPP_
