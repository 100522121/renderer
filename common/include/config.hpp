#ifndef CONFIG_HPP_
#define CONFIG_HPP_

#include "vector.hpp"
#include <cstdint>
#include <utility>

namespace render {

  /**
   * @struct Config
   * @brief Almacena todos los parámetros de configuración para el motor de renderizado.
   */
  struct Config {
    // Relación de aspecto (anchura, altura)
    std::pair<int, int> aspect_ratio{16, 9};
    int image_width{1'920};

    // Parámetro de corrección gamma
    double gamma{2.2};

    // Parámetros del punto de vista
    render::vector camera_position{0.0, 0.0, -10.0};
    render::vector camera_target{0.0, 0.0, 0.0};
    render::vector camera_north{0.0, 1.0, 0.0};
    double field_of_view{90.0};  // en grados

    // Parámetros de renderizado
    int samples_per_pixel{20};
    int max_depth{5};

    // Semillas para generadores de números aleatorios de 64 bits
    uint64_t material_rng_seed{13};
    uint64_t ray_rng_seed{19};

    // Colores de fondo
    render::vector background_dark_color{0.25, 0.5, 1.0};
    render::vector background_light_color{1.0, 1.0, 1.0};
  };

}  // namespace render
#endif
