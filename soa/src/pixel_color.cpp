#ifndef PIXEL_COLOR_HPP
#define PIXEL_COLOR_HPP

#include "pixel_color.hpp"
#include "config.hpp"  // Para render::Config
#include "point_of_view.hpp"
#include "random.hpp"
#include "ray.hpp"  // Para Ray
#include "structs.hpp"
#include "trace.hpp"
#include "vector.hpp"

namespace rendering {

  // Calcular color promedio del pixel usando ray tracing
  render::vector calculate_pixel_color(int i, int j, RenderContext const & ctx) {
    render::vector pixel_color(0, 0, 0);

    for (int s = 0; s < ctx.config->samples_per_pixel; ++s) {
      // Jittering para anti-aliasing
      double const u_rand = static_cast<double>(i) + random_double();
      double const v_rand = static_cast<double>(j) + random_double();

      double const u = u_rand / (ctx.pov->width);
      double const v = v_rand / (ctx.pov->height);

      render::vector const target_point =
          ctx.pov->getOrigin() + u * ctx.pov->getHorizontal() + v * ctx.pov->getVertical();

      Ray const r(ctx.pov->position, target_point - ctx.pov->position);

      TraceParams const trace_p{.background_light = ctx.config->background_light_color,
                                .background_dark  = ctx.config->background_dark_color};
      pixel_color += trace(r, *ctx.scene, ctx.config->max_depth, trace_p);
    }
    return pixel_color / ctx.config->samples_per_pixel;
  }

}  // namespace rendering
#endif  // PIXEL_COLOR_HPP
