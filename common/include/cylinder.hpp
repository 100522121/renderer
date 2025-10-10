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
  double height;      // Uso de la función de magnitud
  vector sup_vector;  // Bases del cilindro
  vector sup_point;
  vector inf_vector;
  vector inf_point;

public:
  // Adaptación de la clase entera para tests objetos
  Cylinder(vector c, double r, std::shared_ptr<Material> const & cm, vector a)
      : Object{c, r, cm}, axis{a}, height{a.magnitude()}, sup_vector{a},
        sup_point{c.getX() + height * 0.5 * a.normalized().getX(),  // cálculos con "a" normalizado
                  c.getY() + height * 0.5 * a.normalized().getY(),
                  c.getZ() + height * 0.5 * a.normalized().getZ()},
        inf_vector{-a.getX(), -a.getY(), -a.getZ()},
        inf_point{c.getX() - height * 0.5 * a.normalized().getX(),
                  c.getY() - height * 0.5 * a.normalized().getY(),
                  c.getZ() - height * 0.5 * a.normalized().getZ()} { }

  [[nodiscard]] vector getAxis() const;
  [[nodiscard]] double getHeight() const;
  [[nodiscard]] vector getSupVector() const;
  [[nodiscard]] vector getSupPoint() const;
  [[nodiscard]] vector getInfVector() const;
  [[nodiscard]] vector getInfPoint() const;
};
#endif
