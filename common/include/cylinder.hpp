#ifndef CYLINDER_HPP_
#define CYLINDER_HPP_

#include "material.hpp"
#include "object.hpp"
#include "vector.hpp"
#include <cmath>
#include <memory> // Para shared_ptr de Material

class Cylinder : public Object {
private:
  vector axis;        // Vector del eje del cilindro. Se ASUME NORMALIZADO en el constructor.
  double height;      // Magnitud del eje (altura del cilindro).
  vector sup_point;   // Punto central de la base superior.
  vector inf_point;   // Punto central de la base inferior.

public:
  // Constructor: 'a' es el vector del eje. Se normaliza aquí y se usa para cálculos.
  Cylinder(vector const & c, double r, std::shared_ptr<Material> const & cm, vector const & a)
      : Object{c, r, cm}, height{a.magnitude()} { // Calcula height y luego normaliza 'a'.
    this->axis = a.normalized(); // Asegura que 'axis' interno esté SIEMPRE normalizado.

    // Cálculos de puntos de base basados en el eje normalizado y la altura.
    vector const half_height_axis = height * 0.5 * this->axis;
    sup_point                     = c + half_height_axis;
    inf_point                     = c - half_height_axis;
  }

  bool intersect(Ray const & r, double t_min, double t_max,
                 ray_hit & hit) const override;

  // Getters para acceso a propiedades.
  [[nodiscard]] vector getAxis() const;
  [[nodiscard]] double getHeight() const;
  [[nodiscard]] vector getSupPoint() const;
  [[nodiscard]] vector getInfPoint() const;

  // REINTRODUCIDO: Getters para sup_vector e inf_vector, ahora derivados de 'axis'.
  [[nodiscard]] vector getSupVector() const { return axis; }
  [[nodiscard]] vector getInfVector() const { return -axis; } // Simplemente el negativo del eje.
};
#endif