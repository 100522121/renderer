#ifndef RENDER_SCENE_HPP
#define RENDER_SCENE_HPP

#include "config.hpp"  // Para render::Config
#include "scene.hpp"   // Para Scene
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace rendering {

  // Helper de truncado robusto para [0,1] -> [0,255]
  inline uint8_t trunc255(double v) {
    return static_cast<uint8_t>(std::clamp(v, 0.0, 1.0) * 255.0);
  }

  // Renderizar la escena
  void render_scene(render::Config const & config, Scene const & scene,
                    std::string_view output_filename);

}  // namespace rendering
#endif  // RENDER_SCENE_HPP
