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

// La función está correctamente ubicada dentro del namespace 'rendering'.
namespace rendering {

  // Esta es la definición de la función 'create_image'.
  ImagePPM create_image(RenderContext const & ctx) {
    ImagePPM image;
    image.width  = ctx.pov->width;
    image.height = ctx.pov->getHeight();
    image.pixels.resize(static_cast<size_t>(image.width) * static_cast<size_t>(image.height));

    for (int j = 0; j < image.height; ++j) {
      std::cout << "\rScanlines remaining: " << (image.height - 1 - j) << ' ' << std::flush;
      for (int i = 0; i < image.width; ++i) {
        render::vector const avg_color = calculate_pixel_color(i, j, ctx);

        auto r_val = std::pow(avg_color.getX(), 1.0 / ctx.config->gamma);
        auto g_val = std::pow(avg_color.getY(), 1.0 / ctx.config->gamma);
        auto b_val = std::pow(avg_color.getZ(), 1.0 / ctx.config->gamma);

        size_t const index =
            static_cast<size_t>(j) * static_cast<size_t>(image.width) + static_cast<size_t>(i);
        image.pixels[index] = {static_cast<int>(std::clamp(r_val * 255.999, 0.0, 255.0)),
                               static_cast<int>(std::clamp(g_val * 255.999, 0.0, 255.0)),
                               static_cast<int>(std::clamp(b_val * 255.999, 0.0, 255.0))};
      }
    }
    std::cout << "\nDone rendering.\n";
    return image;
  }

}  // namespace rendering
