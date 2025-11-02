#pragma once  // Directiva para evitar la inclusión múltiple del archivo

// INCLUDES NECESARIOS PARA LAS DECLARACIONES
#include "config.hpp"
#include "point_of_view.hpp"
#include "ppm.hpp"
#include "scene.hpp"
#include "vector.hpp"
#include <string_view>

// Se crea un namespace con nombre para organizar las funciones auxiliares
namespace render_aux {

  // La estructura de contexto se define aquí para que sea visible
  struct RenderContext {
    PointOfView const * pov;
    render::Config const * config;
    Scene const * scene;
  };

  // --- DECLARACIONES DE LAS FUNCIONES AUXILIARES ---

  /**
   * @brief Calcula el color de un píxel específico promediando múltiples muestras.
   */
  render::vector calculate_pixel_color(int i, int j, RenderContext const & ctx);

  /**
   * @brief Crea la imagen completa renderizando cada píxel.
   */
  ImagePPM create_image(RenderContext const & ctx);

  /**
   * @brief Orquesta el proceso completo de renderizado de la escena.
   */
  void render_scene(render::Config const & config, Scene const & scene,
                    std::string_view output_filename);

}  // namespace render_aux
