#include "../include/trace.hpp"
#include "../include/material.hpp"
#include "../include/ray.hpp"
#include "../include/scene.hpp"
#include "../include/vector.hpp"
#include <algorithm>

using render::vector;

// Producto componente a componente
vector hadamard(vector const & a, vector const & b) {
  return vector{a.getX() * b.getX(), a.getY() * b.getY(), a.getZ() * b.getZ()};
}

// Mezcla lineal
vector mix(vector const & a, vector const & b, double t) {
  // Aseguramos que t esté entre 0 y 1, aunque con el cálculo de background_color debería serlo.
  t = std::min(1.0, std::max(0.0, t));
  return (1.0 - t) * a + t * b;
}

render::vector background_color(Ray const & ray, TraceParams const & p) {
  // 1. Normaliza la dirección del rayo para tener un vector unitario.
  vector const unit_direction = ray.getDirection().normalized();

  // 2. Calcula el factor de mezcla 't'.
  //    Esto mapea la componente Y del vector (que va de -1.0 a 1.0)
  //    a un rango de t que va de 0.0 a 1.0.
  //    t=1.0 para el cielo (Y=1), t=0.0 para la tierra (Y=-1).
  auto t = 0.5 * (unit_direction.getY() + 1.0);

  // 3. Usa la interpolación lineal (lerp) para mezclar los colores.
  //    Cuando t=0 (abajo), se usa el color claro.
  //    Cuando t=1 (arriba), se usa el color oscuro.
  //    Esta es la fórmula correcta para el gradiente.
  return (1.0 - t) * p.background_light + t * p.background_dark;
}

// Función recursiva principal, depth->controla rebotes
vector trace(Ray const & ray, Scene const & scene, int depth, TraceParams const & p) {
  if (depth <= 0) {
    return vector{0.0, 0.0, 0.0};
  }
  ray_hit rec{};
  bool hit_anything = false;
  double closest    = p.t_max;

  // Buscar intersección más cercana
  for (auto const & obj : scene.objects) {
    ray_hit tmp{};
    if (obj->intersect(ray, p.t_min, closest, tmp)) {
      hit_anything = true;
      closest      = tmp.t;
      rec          = tmp;
    }
  }

  if (hit_anything and rec.material) {
    vector attenuation;
    // Inicializar 'scattered' para evitar advertencias de uso sin inicializar
    Ray scattered({0, 0, 0}, {0, 0, 0});
    bool scattered_flag = false;

    // Llamar al scatter adecuado
    if (auto * m = dynamic_cast<Matte *>(rec.material.get())) {
      scattered_flag = m->scatter(ray, rec, attenuation, scattered);
    } else if (auto * m = dynamic_cast<Metal *>(rec.material.get())) {
      scattered_flag = m->scatter(ray, rec, attenuation, scattered);
    } else if (auto * m = dynamic_cast<Refractive *>(rec.material.get())) {
      scattered_flag = m->scatter(ray, rec, attenuation, scattered);
    }

    if (scattered_flag) {
      return hadamard(attenuation, trace(scattered, scene, depth - 1, p));
    }
    return vector{0.0, 0.0, 0.0};
  }
  // Sin colisión -> fondo degradado
  return background_color(ray, p);
}
