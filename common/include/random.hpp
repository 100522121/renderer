#ifndef RANDOM_HPP_
#define RANDOM_HPP_

#include "vector.hpp"
#include <random>
#include <limits> // Necesario para std::numeric_limits y std::nextafter

// necesitamos un numero entre 0 y 1 , como randint(0,1)
inline double random_double() {
  static std::mt19937 generator;
  // CAMBIO CLAVE: La distribución ahora es [0.0, 1.0) -> std::nextafter(1.0, 0.0)
  // devuelve el siguiente valor de punto flotante representable que es menor que 1.0.
  static std::uniform_real_distribution<double> distribution(0.0, std::nextafter(1.0, 0.0));
  return distribution(generator);
}

// Ahora uno para la difusion unitaria
inline render::vector random_in_unit_sphere() {
  while (true) {
    auto p =
        render::vector(random_double() * 2 - 1, random_double() * 2 - 1, random_double() * 2 - 1);
    if (p.squared_magnitude() < 1) {
      return p;
    }
  }
}

#endif  // RANDOM_HPP_