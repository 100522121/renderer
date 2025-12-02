#ifndef RENDER_SCENE_HPP
#define RENDER_SCENE_HPP

#include "config.hpp"
#include "scene.hpp"
#include <string_view>

namespace rendering {

  // Renderizar la escena
  void render_scene(render::Config const & config, Scene const & scene,
                    std::string_view output_filename);

}  // namespace rendering
#endif  // RENDER_SCENE_HPP
