#pragma once
#include "config.hpp"
#include "scene.hpp"
#include <string_view>

namespace rendering {
    void render_scene(render::Config const & config,
                      Scene const & scene,
                      std::string_view output_filename);
}
