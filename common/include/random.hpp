#ifndef RANDOM_HPP_
#define RANDOM_HPP_

#include "vector.hpp"
#include <random>

// Cda hilo quiere 1 generador, usamos thread_local
inline double random_double() {
  // Inicialización del generador local al hilo.
  // Usar random_device para la semilla inicial de cada hilo para evitar que todos los hilos generen
  // la misma secuencia.
  thread_local std::mt19937 generator{std::random_device{}()};
  // std::nextafter(1.0, 0.0) devuelve el mayor flotante menor que 1.0 (intervalo [0, 1)).
  std::uniform_real_distribution<double> distribution(0.0, std::nextafter(1.0, 0.0));

  return distribution(generator);
}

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
