#include <gtest/gtest.h>
#include <memory>

#include "../aos/include/create_ppm.hpp"
#include "../aos/include/structs.hpp"
#include "../common/include/config.hpp"
#include "../common/include/point_of_view.hpp"
#include "../common/include/scene.hpp"
#include "ppm.hpp"
#include <cstddef>  // Para size_t

using namespace rendering;

class CreateImageTest : public ::testing::Test {
public:
  CreateImageTest() : ctx{} { }

protected:
  void SetUp() override {
    // Configuración básica para las pruebas
    config                         = std::make_unique<render::Config>();
    config->samples_per_pixel      = 1;
    config->max_depth              = 1;
    config->gamma                  = 2.0;
    config->background_light_color = render::vector(1.0, 1.0, 1.0);
    config->background_dark_color  = render::vector(0.5, 0.5, 0.5);
    config->camera_position        = render::vector(0, 0, 0);
    config->camera_target          = render::vector(0, 0, -1);
    config->camera_north           = render::vector(0, 1, 0);
    config->field_of_view          = 90.0;
    config->aspect_ratio           = {1, 1};
    config->image_width            = 4;  // Usar una imagen pequeña para tests rápidos

    // Escena vacía para tests básicos
    scene = std::make_unique<Scene>();
  }

  void setup_context() {
    PointOfView::Params const pov_params{.cfg      = *config,
                                         .position = config->camera_position,
                                         .target   = config->camera_target,
                                         .north    = config->camera_north,
                                         .fov      = config->field_of_view,
                                         .aspect   = config->aspect_ratio,
                                         .width    = config->image_width};
    pov = std::make_unique<PointOfView>(pov_params);

    ctx.config = config.get();
    ctx.pov    = pov.get();
    ctx.scene  = scene.get();
  }

  std::unique_ptr<render::Config> config;
  std::unique_ptr<PointOfView> pov;
  std::unique_ptr<Scene> scene;
  RenderContext ctx;
};

TEST_F(CreateImageTest, EmptyImageWhenWidthIsZero) {
  config->image_width = 0;
  setup_context();

  ImagePPM const img = create_image(ctx);
  EXPECT_EQ(img.width, 0);
  EXPECT_EQ(img.height, 0);
  EXPECT_TRUE(img.pixels.empty());
}

TEST_F(CreateImageTest, CreatesImageWithCorrectDimensions) {
  config->image_width  = 10;
  config->aspect_ratio = {16, 9};
  setup_context();  // pov->height será 5 (10 * 9 / 16)

  ImagePPM const img = create_image(ctx);

  int const expected_height = static_cast<int>(10.0 * (9.0 / 16.0));
  EXPECT_EQ(img.width, 10);
  EXPECT_EQ(img.height, expected_height);
  ASSERT_EQ(img.pixels.size(), static_cast<size_t>(10 * expected_height));
}

TEST_F(CreateImageTest, PixelValuesAreValid) {
  // Asegura que todos los valores de píxeles estén en el rango [0, 255]
  config->image_width = 8;
  config->image_width = 8;
  setup_context();

  ImagePPM const img = create_image(ctx);
  ASSERT_FALSE(img.pixels.empty());

  for (auto const & pixel : img.pixels) {
    EXPECT_GE(pixel.r, 0);
    EXPECT_LE(pixel.r, 255);
    EXPECT_GE(pixel.g, 0);
    EXPECT_LE(pixel.g, 255);
    EXPECT_GE(pixel.b, 0);
    EXPECT_LE(pixel.b, 255);
  }
}
