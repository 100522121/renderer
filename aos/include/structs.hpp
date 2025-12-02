#ifndef STRUCTS_HPP
#define STRUCTS_HPP

#include "config.hpp"
#include "point_of_view.hpp"
#include "scene.hpp"

namespace rendering {

  // La estructura de contexto es la misma que en SOA
  struct RenderContext {
    PointOfView const * pov;
    render::Config const * config;
    Scene const * scene;
  };

}  // namespace rendering
#endif  // STRUCTS_HPP
