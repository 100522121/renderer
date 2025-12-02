#include <gtest/gtest.h>
#include <memory>
#include <utility>
#include <vector>

#include "../aos/include/pixel_color.hpp"  // <-- Cambio aquí
#include "../common/include/config.hpp"
#include "../common/include/point_of_view.hpp"
#include "../common/include/scene.hpp"
#include "../common/include/vector.hpp"

using namespace rendering;

class PixelColorTest : public ::testing::Test {
public:
  PixelColorTest() : ctx{} { }

protected:
  void SetUp() override {
    // Configuración básica para las pruebas
    config                         = std::make_unique<render::Config>();
    config->samples_per_pixel      = 1;  // Un sample para tests deterministas
    config->max_depth              = 1;
    config->background_light_color = render::vector(1.0, 1.0, 1.0);
    config->background_dark_color  = render::vector(0.0, 0.0, 0.0);
    config->camera_position        = render::vector(0, 0, 0);
    config->camera_target          = render::vector(0, 0, -1);
    config->camera_north           = render::vector(0, 1, 0);
    config->field_of_view          = 90.0;
    config->aspect_ratio           = {1, 1};
    config->image_width            = 100;

    // Configurar PointOfView
    PointOfView::Params const pov_params{.cfg      = *config,
                                         .position = config->camera_position,
                                         .target   = config->camera_target,
                                         .north    = config->camera_north,
                                         .fov      = config->field_of_view,
                                         .aspect   = config->aspect_ratio,
                                         .width    = config->image_width};
    pov = std::make_unique<PointOfView>(pov_params);

    // Escena vacía para tests básicos
    scene = std::make_unique<Scene>();

    // Contexto de renderizado
    ctx.config = config.get();
    ctx.pov    = pov.get();
    ctx.scene  = scene.get();
  }

  std::unique_ptr<render::Config> config;
  std::unique_ptr<PointOfView> pov;
  std::unique_ptr<Scene> scene;
  RenderContext ctx;
};

TEST_F(PixelColorTest, CenterPixelLooksAtTarget) {
  // El píxel central debería mirar hacia el target
  int const center_x = config->image_width / 2;
  int const center_y = config->image_width / 2;  // Asumiendo aspect ratio 1.0

  render::vector const color = calculate_pixel_color(center_x, center_y, ctx);

  // Con la escena vacía, debería devolver el color de fondo interpolado
  EXPECT_NEAR(color.getX(), 0.5, 0.1);
  EXPECT_NEAR(color.getY(), 0.5, 0.1);
  EXPECT_NEAR(color.getZ(), 0.5, 0.1);
}

TEST_F(PixelColorTest, CornerPixelsProduceCorrectColors) {
  // Probar las esquinas de la imagen
  std::vector<std::pair<int, int>> const corners = {
    {                      0,                       0}, // Esquina superior izquierda
    {config->image_width - 1,                       0}, // Esquina superior derecha
    {                      0, config->image_width - 1}, // Esquina inferior izquierda
    {config->image_width - 1, config->image_width - 1}  // Esquina inferior derecha
  };

  for (auto const & [x, y] : corners) {
    render::vector const color = calculate_pixel_color(x, y, ctx);

    // Verificar que los valores están en el rango [0,1]
    EXPECT_GE(color.getX(), 0.0);
    EXPECT_LE(color.getX(), 1.0);
    EXPECT_GE(color.getY(), 0.0);
    EXPECT_LE(color.getY(), 1.0);
    EXPECT_GE(color.getZ(), 0.0);
    EXPECT_LE(color.getZ(), 1.0);
  }
}

TEST_F(PixelColorTest, MultiSampleAntiAliasing) {
  // Probar que múltiples samples producen diferentes resultados
  config->samples_per_pixel = 10;

  render::vector const color1 = calculate_pixel_color(50, 50, ctx);
  render::vector const color2 = calculate_pixel_color(50, 50, ctx);

  // Con antialiasing, dos llamadas deberían producir resultados ligeramente diferentes
  EXPECT_NE(color1.getX(), color2.getX());
  EXPECT_NE(color1.getY(), color2.getY());
  EXPECT_NE(color1.getZ(), color2.getZ());
}

TEST_F(PixelColorTest, MaxDepthAffectsColor) {
  // Probar diferentes profundidades máximas
  config->max_depth                 = 0;
  render::vector const color_depth0 = calculate_pixel_color(50, 50, ctx);

  config->max_depth                 = 5;
  render::vector const color_depth5 = calculate_pixel_color(50, 50, ctx);

  // Con diferentes profundidades máximas, los colores deberían ser diferentes
  // aunque en una escena vacía la diferencia podría ser mínima
  EXPECT_NE(color_depth0.getX(), color_depth5.getX());
  EXPECT_NE(color_depth0.getY(), color_depth5.getY());
  EXPECT_NE(color_depth0.getZ(), color_depth5.getZ());
}
