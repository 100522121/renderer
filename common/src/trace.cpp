#include "../include/trace.hpp"
#include "../include/ray.hpp"
#include "../include/material.hpp"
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

vector background_color(Ray const & ray, TraceParams const & p) {
  const vector unit_direction = ray.getDirection().normalized();
  // CORRECCIÓN: Ajustamos el factor 't' para crear un sesgo de iluminación.
  // Usamos una combinación de Y y X, favoreciendo la luz desde arriba (+Y) y la derecha (+X).
  // Multiplicamos X por un factor (ej. 0.5) para darle menos peso que al cielo/tierra (Y).
  double const combined_value = unit_direction.getY() + 0.5 * unit_direction.getX();
  
  // t: transforma el rango del combined_value (aprox. [-1.5, 1.5]) al rango [0, 1]
  const double t                      = 0.5 * (combined_value / 1.5 + 1.0);
  // t=0 -> y=-1 (abajo): color claro;  t=1 -> y=+1 (arriba): color oscuro (azul)

  // Si t < 0.5 (tiende a 0), devuelve el color oscuro (fondo).
  // Si t > 0.5 (tiende a 1), devuelve el color claro (luz).
  // Esto invierte la lógica tradicional para modelar un cielo más oscuro en el fondo (horizonte)
  // y más claro en el punto de luz (arriba a la derecha).
  return (1.0 - t) * p.background_dark + t * p.background_light;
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