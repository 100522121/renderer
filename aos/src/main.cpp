// INCLUDES DE AOS
#include "config.hpp"
#include "config_parser.hpp"
#include "point_of_view.hpp"
#include "ppm.hpp"
#include "random.hpp"
#include "ray.hpp"
#include "scene.hpp"
#include "scene_parser.hpp"
#include "trace.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

namespace {

  // La estructura de contexto es la misma que en SOA
  struct RenderContext {
    PointOfView const * pov;
    render::Config const * config;
    Scene const * scene;
  };

  // La función para calcular el color de un píxel es la misma
  render::vector calculate_pixel_color(int i, int j, RenderContext const & ctx) {
    render::vector pixel_color(0, 0, 0);
    for (int s = 0; s < ctx.config->samples_per_pixel; ++s) {
      // Usamos random_double() para el antialiasing, igual que en SOA
      auto const u = (static_cast<double>(i) + random_double()) / (ctx.pov->width - 1);
      auto const v = (static_cast<double>(j) + random_double()) / (ctx.pov->height - 1);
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

    std::cout << "Rendering a " << pov.width << "x" << pov.getHeight() << " image (AOS)...\n";

    ImagePPM const image = create_image(ctx);

    std::cout << "Saving image to " << output_filename << "...\n";
    save_ppm(std::string(output_filename), image);
    std::cout << "Image saved successfully.\n";
  }

}  // namespace

int main(int argc, char * argv[]) {
  try {
    if (argc != 4) {
      std::cerr << "Error: Invalid number of arguments.\n"
                << "Usage: ./render-aos <config_file> <scene_file> <output_file>\n";
      return 1;
    }

    std::vector<std::string_view> const args(argv + 1, argv + argc);
    std::string_view const config_filename = args[0];
    std::string_view const scene_filename  = args[1];
    std::string_view const output_filename = args[2];

    render::Config const config =
        render::ConfigParser::parse_from_file(std::string(config_filename));
    Scene const scene = SceneParser::parse_file(std::string(scene_filename));

    render_scene(config, scene, output_filename);

  } catch (std::exception const & e) {
    std::cerr << "Exception caught: " << e.what() << '\n';
    return 1;
  } catch (...) {
    std::cerr << "Unknown exception caught.\n";
    return 1;
  }
  return 0;
}
