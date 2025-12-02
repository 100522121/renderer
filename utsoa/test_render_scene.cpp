#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <memory>

#include "../common/include/config.hpp"
#include "../common/include/scene.hpp"
#include "../common/include/vector.hpp"
#include "../soa/include/render_scene.hpp"
#include <ios>
#include <string>
#include <utility>  // Para std::pair

using namespace rendering;
namespace fs = std::filesystem;

class RenderSceneTest : public ::testing::Test {
protected:
  void SetUp() override {
    // Configuración básica para las pruebas
    config                         = std::make_unique<render::Config>();
    config->samples_per_pixel      = 1;
    config->max_depth              = 1;
    config->gamma                  = 2.0;
    config->background_light_color = render::vector(1.0, 1.0, 1.0);
    config->background_dark_color  = render::vector(0.0, 0.0, 0.0);
    config->camera_position        = render::vector(0, 0, 0);
    config->camera_target          = render::vector(0, 0, -1);
    config->camera_north           = render::vector(0, 1, 0);
    config->field_of_view          = 90.0;
    config->aspect_ratio           = {1, 1};
    config->image_width            = 100;

    // Escena vacía para tests básicos
    scene = std::make_unique<Scene>();

    // Directorio temporal para outputs
    test_output_dir = fs::temp_directory_path() / "render_scene_tests";
    fs::create_directories(test_output_dir);
  }

  void TearDown() override {
    // Limpiar archivos temporales
    fs::remove_all(test_output_dir);
  }

  std::unique_ptr<render::Config> config;
  std::unique_ptr<Scene> scene;
  fs::path test_output_dir;

  bool static verify_ppm_file(fs::path const & path, int expected_width, int expected_height) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
      return false;
    }

    // Verificar header PPM
    std::string magic;
    int width = 0, height = 0, maxval = 0;
    file >> magic >> width >> height >> maxval;

    return magic == "P6" and
           width == expected_width and
           height == expected_height and
           maxval == 255;
  }
};

TEST_F(RenderSceneTest, Trunc255Function) {
  // Test the trunc255 helper function
  EXPECT_EQ(trunc255(0.0), 0);
  EXPECT_EQ(trunc255(1.0), 255);
  EXPECT_EQ(trunc255(0.5), 127);
  EXPECT_EQ(trunc255(-1.0), 0);   // Should clamp negative values
  EXPECT_EQ(trunc255(2.0), 255);  // Should clamp values > 1.0
}
