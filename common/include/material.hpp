#pragma once  // compila 1 vez
#include "vector.hpp"

class Material {
  // clase genérica de material
public:
  Material() = default;  // recomendacion default vscode
};

class Matte : public Material {
  // clase de material mate
public:
  render::vector reflectance;  // reflectancia en vector rgb

  Matte(render::vector const cr) : reflectance(cr) { }
};

class Metal : public Material {
  // clase de material mate
public:
  render::vector reflectance;  // reflectancia en vector rgb
  double diffusion;            // difusión del material

  Metal(render::vector const cr, double cd) : reflectance(cr), diffusion(cd) { }
};

class Refractive : public Material {
  // clase de material mate
public:
  double refraction_index;

  Refractive(double cr) : refraction_index(cr) { }
};
