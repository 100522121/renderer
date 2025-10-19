#ifndef CYLINDER_HPP_
#define CYLINDER_HPP_

#include "material.hpp"
#include "object.hpp"
#include "vector.hpp"
#include <cmath>

class Cylinder : public Object {
  // Clase del cilindro, inheritance a object
private:
  vector axis;        // Vector normal "a" unitario de la dirección del axis del cilindro.
  double height;      // Magnitud del axis
  vector sup_vector;  // Bases del cilindro
  vector sup_point;
  vector inf_vector;
  vector inf_point;

public:
  // Adaptación de la clase entera para tests objetos
  Cylinder(vector const & c, double r, std::shared_ptr<Material> const & cm, vector const & a)
      : Object{c, r, cm}, axis{a}, height{a.magnitude()}, sup_vector{a},
        inf_vector{-a.getX(), -a.getY(), -a.getZ()} {
    vector const half_height_norm = height * 0.5 * a.normalized();  // Cálculos con "a" normalizado
    sup_point                     = c + half_height_norm;
    inf_point                     = c - half_height_norm;
  }

  bool intersect(Ray const & r, double t_min, double t_max,
                 ray_hit & hit) const override;  // lo tenemos en objeto, aqui tambien
  [[nodiscard]] vector getAxis() const;
  [[nodiscard]] double getHeight() const;
  [[nodiscard]] vector getSupVector() const;
  [[nodiscard]] vector getSupPoint() const;
  [[nodiscard]] vector getInfVector() const;
  [[nodiscard]] vector getInfPoint() const;
};
#endif
