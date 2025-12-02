// Archivo: rendering.hpp

#ifndef RENDERING_HPP
#define RENDERING_HPP

// Se necesitan estas cabeceras porque los tipos se usan en la declaración de la función.
#include "config.hpp"
#include "scene.hpp"
#include <string_view>

namespace rendering {

  // Esta es la función principal que el "mundo exterior" (main) va a llamar.
  void render_scene(render::Config const & config, Scene const & scene,
                    std::string_view output_filename);

}  // namespace rendering

#endif  // RENDERING_HPP
