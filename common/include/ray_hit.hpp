#ifndef RAY_HIT_HPP_
#define RAY_HIT_HPP_

#include "ray.hpp"
#include "vector.hpp"
#include <memory>

class Material;
class Ray;

struct ray_hit {
  // La estructura para el resultado de colisión rayo-objeto

  render::vector point;                // donde chocas
  render::vector normal;               // define orientación
  double t = 0.0;                      // distancia total
  std::shared_ptr<Material> material;  // material del objeto
  bool front_face = false;             // true si es cara frontal, false si es cara trasera

  // vamos a hacer que nuestro vector normal apunte contra el rayo

  void set_face_normal(Ray const & r, render::vector const & outward_normal) {
    front_face = r.getDirection().dot(outward_normal) < 0;
    normal     = front_face ? outward_normal : -outward_normal;
  }
};

#endif
