#include "pixel_color.hpp"

#include "config.hpp"
#include "point_of_view.hpp"
#include "random.hpp"
#include "ray.hpp"
#include "structs.hpp"
#include "trace.hpp"
#include "vector.hpp"

namespace rendering {

  // La función para calcular el color de un píxel es la misma
  render::vector calculate_pixel_color(int i, int j, RenderContext const & ctx) {
    render::vector pixel_color(0, 0, 0);
    for (int s = 0; s < ctx.config->samples_per_pixel; ++s) {
      // Usamos random_double() para el antialiasing, igual que en SOA
      auto const u = (static_cast<double>(i) + random_double()) / (ctx.pov->width);
      auto const v = (static_cast<double>(j) + random_double()) / (ctx.pov->height);
      Ray const r(ctx.pov->position, ctx.pov->getOrigin() +
                                         u * ctx.pov->getHorizontal() +
                                         v * ctx.pov->getVertical() -
                                         ctx.pov->position);
      TraceParams const trace_p{.background_light = ctx.config->background_light_color,
                                .background_dark  = ctx.config->background_dark_color};
      pixel_color += trace(r, *ctx.scene, ctx.config->max_depth, trace_p);
    }
    return pixel_color / ctx.config->samples_per_pixel;
  }

}  // namespace rendering
