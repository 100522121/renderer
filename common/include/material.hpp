#ifndef MATERIAL_HPP_
#define MATERIAL_HPP_

#include "vector.hpp"

using render::vector;  // Cambio de adaptación para tests objetos

class Material {
  // clase genérica de material
public:
  Material() = default;  // recomendacion default vscode
};

class Matte : public Material {
  // clase de material mate
private:
  vector reflectance;  // reflectancia en vector rgb

public:
  [[nodiscard]] render::vector getReflectance() const {
    return reflectance;
  }  // Cambio de adaptación para tests objetos

  Matte(vector const cr) : reflectance(cr) { }
};

class Metal : public Material {
  // clase de material mate
private:
  vector reflectance;  // reflectancia en vector rgb
  double diffusion;    // difusión del material
public:
  [[nodiscard]] render::vector getReflectance() const {
    return reflectance;
  }  // Cambio de adaptación para tests objetos

  [[nodiscard]] double getDiffusion() const {
    return diffusion;
  }  // Cambio de adaptación para tests objetos

  Metal(vector const cr, double cd) : reflectance(cr), diffusion(cd) { }
};

class Refractive : public Material {
  // clase de material mate
private:
  double refraction_index;

public:
  [[nodiscard]] double getRefractionIndex() const {
    return refraction_index;
  }  // Cambio de adaptación para tests objetos

  Refractive(double cr) : refraction_index(cr) { }
};

#endif  // MATERIAL_HPP_
