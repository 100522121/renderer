#include "render_scene.hpp"
#include "config.hpp"
#include "create_ppm.hpp"
#include "pixel_color.hpp"
#include "point_of_view.hpp"
#include "ppm.hpp"
#include "scene.hpp"
#include "structs.hpp"
#include "vector.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <tbb/tbb.h>
#include <vector>

namespace rendering {

  // Renderizar la escena
  void render_scene(render::Config const & config, Scene const & scene,
                    std::string_view output_filename) {
    PointOfView::Params const pov_params{.cfg      = config,
                                         .position = config.camera_position,
                                         .target   = config.camera_target,
                                         .north    = config.camera_north,
                                         .fov      = config.field_of_view,
                                         .aspect   = config.aspect_ratio,
                                         .width    = config.image_width};
    PointOfView const pov(pov_params);
    RenderContext const ctx{&pov, &config, &scene};
    std::cout << "Rendering a " << pov.width << "x" << pov.getHeight()
              << " image (SOA Parallel)...\n";
    auto const total_pixels = static_cast<size_t>(pov.width) * static_cast<size_t>(pov.getHeight());
    std::vector<uint8_t> r_channel(total_pixels), g_channel(total_pixels), b_channel(total_pixels);
    tbb::parallel_for(
        tbb::blocked_range2d<int>(0, pov.getHeight(), 0, pov.width),
        [&](tbb::blocked_range2d<int> const & range) {
          // Iteramos sobre el rango de filas y el rango de columnas
          for (int j = range.rows().begin(); j != range.rows().end(); ++j) {
            for (int i = range.cols().begin(); i != range.cols().end(); ++i) {
              render::vector const avg_color = calculate_pixel_color(i, j, ctx);
              double const r_val             = std::pow(avg_color.getX(), 1.0 / config.gamma);
              double const g_val             = std::pow(avg_color.getY(), 1.0 / config.gamma);
              double const b_val             = std::pow(avg_color.getZ(), 1.0 / config.gamma);
              // truncado robusto
              size_t const index =
                  static_cast<size_t>(j) * static_cast<size_t>(pov.width) + static_cast<size_t>(i);
              // Escritura concurrente segura ya que 'index' es disjunto para cada iteración
              r_channel[index] = trunc255(r_val);
              g_channel[index] = trunc255(g_val);
              b_channel[index] = trunc255(b_val);
            }
          }
        });

    std::cout << "\nDone rendering.\n";
    std::cout << "Saving image to " << output_filename << "...\n";
    SOAChannels const channels = {&r_channel, &g_channel, &b_channel};
    ImagePPM const final_image = create_ppm_from_soa(pov.width, pov.getHeight(), channels);
    save_ppm(std::string(output_filename), final_image);

    std::cout << "Image saved successfully.\n";
  }

}  // namespace rendering
