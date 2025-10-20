#ifndef MATERIAL_HPP_
#define MATERIAL_HPP_

#include "ray.hpp"
#include "ray_hit.hpp"
#include "vector.hpp"

using render::vector;
struct ray_hit;  // Forward declaration

class Material {
public:
  // Corrección de Clang-Tidy: Aplicar la "Regla de los Cinco"
  Material()                             = default;
  Material(Material const &)             = default;
  Material(Material &&)                  = default;
  Material & operator=(Material const &) = default;
  Material & operator=(Material &&)      = default;
  virtual ~Material()                    = default;

  // Interfaz común para todos los materiales
  [[nodiscard]] virtual bool scatter(Ray const & r_in, ray_hit const & rec, vector & attenuation,
                                     Ray & scattered) const = 0;
};

class Matte : public Material {
private:
  vector reflectance;

public:
  Matte(vector refl) : reflectance(refl) { }

  void setReflectance(vector refl);
  [[nodiscard]] vector getReflectance() const;

  [[nodiscard]] bool scatter(Ray const & r_in, ray_hit const & rec, vector & attenuation,
                             Ray & scattered) const override;
};

class Metal : public Material {
private:
  vector reflectance;
  double diffusion;

public:
  Metal(vector refl, double diff) : reflectance(refl), diffusion(diff) { }

  void setReflectance(vector refl);
  [[nodiscard]] vector getReflectance() const;
  [[nodiscard]] double getDiffusion() const;

  // Adaptación a la nueva interfaz
  [[nodiscard]] bool scatter(Ray const & r_in, ray_hit const & rec, vector & attenuation,
                             Ray & scattered) const override;
};

class Refractive : public Material {
private:
  double refraction;

public:
  Refractive(double refract) : refraction(refract) { }

  [[nodiscard]] double getRefraction() const;

  // Adaptación a la nueva interfaz
  [[nodiscard]] bool scatter(Ray const & r_in, ray_hit const & rec, vector & attenuation,
                             Ray & scattered) const override;
};

#endif
