#include "../../common/include/vector.hpp"
#include <exception>
#include <iostream>

// render-aos: Ejcutable AOS

#ifdef RENDER_AOS_MAIN

 #include "config_parser.hpp"
 #include "point_of_view.hpp"
 #include "ppm.hpp"
 #include "ray.hpp"
 #include "scene_parser.hpp"
 #include "trace.hpp"
 #include <algorithm>
 #include <cmath>

int main(int argc, char ** argv) {
  if (argc != 4) {
    std::cerr << "Uso: render-aos <config.txt> <scene.txt> <output.ppm>\n";
    return 1;
  }

  try {
    std::string const config_path = argv[1];
    std::string const scene_path  = argv[2];
    std::string const output_path = argv[3];

    // Parsear archivos de configuración y escena
    render::Config cfg = render::ConfigParser::parse_from_file(config_path);
    Scene scene        = SceneParser::parse_file(scene_path);

    // Inicializar punto de vista
    PointOfView::Params params{cfg};
    PointOfView pov(params);

    // Preparar estructura de imagen
    ImagePPM image;
    image.width = cfg.image_width;
    image.height =
        static_cast<int>(cfg.image_width * cfg.aspect_ratio.second / cfg.aspect_ratio.first);
    image.pixels.resize(static_cast<size_t>(image.width) * static_cast<size_t>(image.height));

    // Configurar parámetros de trazado
    TraceParams trace_params;
    trace_params.background_light = cfg.background_light_color;
    trace_params.background_dark  = cfg.background_dark_color;

    int const spp       = cfg.samples_per_pixel;
    int const max_depth = cfg.max_depth;
    double const gamma  = cfg.gamma;

    std::cerr << "Iniciando render AOS: " << image.width << "x" << image.height << " @ " << spp
              << " spp, profundidad " << max_depth << "\n";

    // Bucle principal de renderizado
    for (int y = 0; y < image.height; ++y) {
      for (int x = 0; x < image.width; ++x) {
        render::vector color_acc(0.0, 0.0, 0.0);

        for (int s = 0; s < spp; ++s) {
          double u = (static_cast<double>(x) + 0.5) / static_cast<double>(image.width);
          double v = (static_cast<double>(y) + 0.5) / static_cast<double>(image.height);

          render::vector pixel_dir =
              pov.getOrigin() + u * pov.getHorizontal() + v * pov.getVertical() - pov.position;

          Ray ray(pov.position, pixel_dir.normalized());
          color_acc += trace(ray, scene, max_depth, trace_params);
        }

        // Promedio y corrección gamma
        color_acc /= static_cast<double>(spp);
        color_acc = render::vector{std::pow(color_acc.getX(), 1.0 / gamma),
                                   std::pow(color_acc.getY(), 1.0 / gamma),
                                   std::pow(color_acc.getZ(), 1.0 / gamma)};

        // Escalado y almacenamiento en la imagen
        image.pixels[static_cast<size_t>(y) * static_cast<size_t>(image.width) +
                     static_cast<size_t>(x)] =
            Color{static_cast<int>(255.0 * std::clamp(color_acc.getX(), 0.0, 1.0)),
                  static_cast<int>(255.0 * std::clamp(color_acc.getY(), 0.0, 1.0)),
                  static_cast<int>(255.0 * std::clamp(color_acc.getZ(), 0.0, 1.0))};
      }

      // Progreso en consola cada 16 líneas
      if (y % 16 == 0) {
        double progress = 100.0 * (static_cast<double>(y) / image.height);
        std::cerr << "Progreso: " << static_cast<int>(progress) << "% completado\n";
      }
    }

    // Guardar resultado
    save_ppm(output_path, image);
    std::cerr << "Render completado. Imagen guardada en: " << output_path << "\n";
  } catch (std::exception const & e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  } catch (...) {
    std::cerr << "Error desconocido.\n";
    return 1;
  }

  return 0;
}

#else

// try-catch añadido para evitar excepciones del main en vector
int main() {
  try {
    std::cout << "Starting AOS rendering\n";
    render::vector const vec{1.0, 2.0, 3.0};
    std::cout << "Vector magnitude: " << vec.magnitude() << '\n';
  } catch (std::exception const & e) {
    std::cout << "Exception caught: " << e.what() << '\n';
    return 1;
  } catch (...) {
    std::cout << "Unknown exception caught.\n";
    return 1;
  }
  return 0;
}
#endif
