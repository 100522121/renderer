#include "create_ppm.hpp"
#include "pixel_color.hpp"
#include "point_of_view.hpp"
#include "ppm.hpp"
#include "structs.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>

#include <tbb/tbb.h>

namespace rendering {

  ImagePPM create_image(RenderContext const & ctx) {
    ImagePPM image;
    image.width  = ctx.pov->width;
    image.height = ctx.pov->getHeight();
    image.pixels.resize(static_cast<size_t>(image.width) * static_cast<size_t>(image.height));

    std::cout << "Starting parallel rendering (AOS)...\n";

    // Paralelizamos el bucle exterior (las filas).
    tbb::parallel_for(
        tbb::blocked_range<int>(0, image.height), [&](tbb::blocked_range<int> const & r) {
          // Iteramos sobre el sub-rango asignado a este hilo
          for (int j = r.begin(); j != r.end(); ++j) {
            for (int i = 0; i < image.width; ++i) {
              render::vector const avg_color = calculate_pixel_color(i, j, ctx);

              auto r_val = std::pow(avg_color.getX(), 1.0 / ctx.config->gamma);
              auto g_val = std::pow(avg_color.getY(), 1.0 / ctx.config->gamma);
              auto b_val = std::pow(avg_color.getZ(), 1.0 / ctx.config->gamma);

              size_t const index = static_cast<size_t>(j) * static_cast<size_t>(image.width) +
                                   static_cast<size_t>(i);

              // Escritura directa al vector. seguro porque 'index' es único para cada (i,j),
              image.pixels[index] = {static_cast<int>(std::clamp(r_val * 255.999, 0.0, 255.0)),
                                     static_cast<int>(std::clamp(g_val * 255.999, 0.0, 255.0)),
                                     static_cast<int>(std::clamp(b_val * 255.999, 0.0, 255.0))};
            }
          }
        },
        tbb::auto_partitioner());

    std::cout << "\nDone rendering.\n";
    return image;
  }

}  // namespace rendering
