#ifndef MATERIAL_HPP_
#define MATERIAL_HPP_

#include "vector.hpp"

using render::vector;  // Cambio de adaptación para tests objetos

class Material {
public:
  Material() = default;

};

class Matte : public Material {
private:
  vector reflectancia;

public:
  Matte(vector refl) : reflectancia(refl) { }
  void setReflectancia(vector refl);
  [[nodiscard]] vector getReflectancia() const;
};

class Metal : public Material {
  // clase de material mate
private:
  vector reflectancia;
  double diffusion;

public:
  Metal(vector refl, double diff) : reflectancia(refl), diffusion(diff) { }
  void setReflectancia(vector refl);
  [[nodiscard]] vector getReflectancia() const;
  [[nodiscard]] double getDiffusion() const;
};

class Refractive : public Material {
private:
  double refraction;

public:
  Refractive(double refract) : refraction(refract) { }
  [[nodiscard]] double getRefraction() const;
};

#endif
