#pragma once
#include "ray.hpp"
#include "ray_hit.hpp"
#include "scene.hpp"
#include "vector.hpp"
#include <cmath>
#include <limits>

// Parámetros del trazado
struct TraceParams {
  double t_min = 1e-3;  // Evita auto-intesrsección
  double t_max = std::numeric_limits<double>::infinity();
  render::vector background_light{1.0, 1.0, 1.0};
  render::vector background_dark{0.5, 0.7, 0.9};
};

render::vector hadamard(render::vector const & a, render::vector const & b);
render::vector mix(render::vector const & a, render::vector const & b, double t);
render::vector background_color(Ray const & ray, TraceParams const & p = {});
render::vector trace(Ray const & ray, Scene const & scene, int depth, TraceParams const & p = {});
