// =============================================================================
// INCLUDES NECESARIOS
// =============================================================================
#include "config.hpp"  // Para render::Config
#include "config_parser.hpp"
#include "point_of_view.hpp"
#include "ppm.hpp"
#include "random.hpp"
#include "ray.hpp"    // Para Ray
#include "scene.hpp"  // Para Scene
#include "scene_parser.hpp"
#include "trace.hpp"
#include "vector.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>  // Para size_t
#include <cstdint>
#include <exception>  // Para std::exception
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

namespace {

  struct SOAChannels {
    std::vector<uint8_t> * r;
    std::vector<uint8_t> * g;
    std::vector<uint8_t> * b;
  };

  struct RenderContext {
    PointOfView const * pov;
    render::Config const * config;
    Scene const * scene;
  };

// Helper para crear imagen PPM desde SOA (r,g,b channels)
static ImagePPM create_ppm_from_soa(int width, int height, SOAChannels const & channels) {
    ImagePPM image;
    image.width  = width;
    image.height = height;
    image.pixels.reserve(channels.r->size());

    for (size_t i = 0; i < channels.r->size(); ++i) {
      image.pixels.push_back({static_cast<int>((*channels.r)[i]),
                              static_cast<int>((*channels.g)[i]),
                              static_cast<int>((*channels.b)[i])});
    }
    return image;
  }

// Calcular color promedio del pixel usando ray tracing
static render::vector calculate_pixel_color(int i, int j, RenderContext const & ctx) {
    render::vector pixel_color(0, 0, 0);

    for (int s = 0; s < ctx.config->samples_per_pixel; ++s) {
        // Jittering para anti-aliasing
        double u_rand = static_cast<double>(i) + random_double();
        double v_rand = static_cast<double>(j) + random_double();
        
        double u = u_rand / (ctx.pov->width);
        double v = v_rand / (ctx.pov->height);

        render::vector const target_point = ctx.pov->getOrigin() 
                                          + u * ctx.pov->getHorizontal() 
                                          + v * ctx.pov->getVertical();

        Ray const r(ctx.pov->position, target_point - ctx.pov->position);

        TraceParams const trace_p{.background_light = ctx.config->background_light_color,
                                  .background_dark  = ctx.config->background_dark_color};
        pixel_color += trace(r, *ctx.scene, ctx.config->max_depth, trace_p);
    }
    return pixel_color / ctx.config->samples_per_pixel;
  }

// Helper de truncado robusto para [0,1] -> [0,255]
inline uint8_t trunc255(double v) {
    return static_cast<uint8_t>(std::clamp(v, 0.0, 1.0) * 255.0);
}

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

    std::cout << "Rendering a " << pov.width << "x" << pov.getHeight() << " image...\n";
    auto const total_pixels = static_cast<size_t>(pov.width) * static_cast<size_t>(pov.getHeight());
    std::vector<uint8_t> r_channel(total_pixels), g_channel(total_pixels), b_channel(total_pixels);

for (int j = 0; j < pov.getHeight(); ++j) {
    std::cout << "\rScanlines remaining: " << (pov.getHeight() - 1 - j) << ' ' << std::flush;
    for (int i = 0; i < pov.width; ++i) {
        render::vector const avg_color = calculate_pixel_color(i, j, ctx);

        // Aplicar corrección Gamma
        double r_val = std::pow(avg_color.getX(), 1.0 / config.gamma);
        double g_val = std::pow(avg_color.getY(), 1.0 / config.gamma);
        double b_val = std::pow(avg_color.getZ(), 1.0 / config.gamma);

        // Clamp y truncado robusto
        size_t index = static_cast<size_t>(j) * static_cast<size_t>(pov.width) + static_cast<size_t>(i);

        r_channel[index] = trunc255(r_val);
        g_channel[index] = trunc255(g_val);
        b_channel[index] = trunc255(b_val);
    }
}

    std::cout << "\nDone rendering.\n";

    std::cout << "Saving image to " << output_filename << "...\n";
    SOAChannels const channels = {&r_channel, &g_channel, &b_channel};
    ImagePPM const final_image = create_ppm_from_soa(pov.width, pov.getHeight(), channels);
    save_ppm(std::string(output_filename), final_image);
    std::cout << "Image saved successfully.\n";
  }

}  // namespace

int main(int argc, char * argv[]) {
  try {
    if (argc != 4) {
      std::cerr << "Error: Invalid number of arguments.\n"
                << "Usage: ./render-soa <config_file> <scene_file> <output_file>\n";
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
