#ifndef PIXEL_COLOR_HPP
#define PIXEL_COLOR_HPP

#include "structs.hpp"
#include "vector.hpp"

namespace rendering {

  // La función para calcular el color de un píxel es la misma
  render::vector calculate_pixel_color(int i, int j, RenderContext const & ctx);

}  // namespace rendering
#endif  // PIXEL_COLOR_HPP
