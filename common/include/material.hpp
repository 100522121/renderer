#ifndef MATERIAL_HPP_
#define MATERIAL_HPP_

#include "ray.hpp"
#include "vector.hpp"

using render::vector;  // Cambio de adaptación para tests objetos

class Material {
public:
  Material() = default;
};

class Matte : public Material {
private:
  vector reflectance;

public:
  Matte(vector refl) : reflectance(refl) { }

  void setReflectance(vector refl);
  [[nodiscard]] vector getReflectance() const;
};

class Metal : public Material {
  // clase de material mate
private:
  vector reflectance;
  double diffusion;

public:
  Metal(vector refl, double diff) : reflectance(refl), diffusion(diff) { }

  void setReflectance(vector refl);
  [[nodiscard]] vector getReflectance() const;
  [[nodiscard]] double getDiffusion() const;

  // método para reflejar en metálico

  [[nodiscard]] Ray scatter(Ray const & ray_entering, vector const & point,
                            vector const & normal) const;
};

class Refractive : public Material {
private:
  double refraction;

public:
  Refractive(double refract) : refraction(refract) { }

  [[nodiscard]] double getRefraction() const;
  [[nodiscard]] Ray scatter(Ray const & ray_original, vector const & inter_point,
                            vector const & inter_norm) const;
};

#endif
