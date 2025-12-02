#ifndef STRUCTS_HPP
#define STRUCTS_HPP

#include "config.hpp"  // Para render::Config
#include "point_of_view.hpp"
#include "scene.hpp"  // Para Scene
#include <cstdint>
#include <vector>

namespace rendering {

  struct SOAChannels {
    std::vector<uint8_t> * r;
    std::vector<uint8_t> * g;
    std::vector<uint8_t> * b;
  };

  struct RenderContext {
    PointOfView const * pov;
    render::Config const * config;
    Scene const * scene;
  };

}  // namespace rendering
#endif  // STRUCTS_HPP
