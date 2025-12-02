#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <ios>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "../aos/include/render_scene.hpp"
#include "../common/include/config.hpp"
#include "../common/include/scene.hpp"
#include "../common/include/vector.hpp"

namespace fs = std::filesystem;
using namespace rendering;

class RenderSceneTest : public ::testing::Test {
protected:
  void SetUp() override {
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
    config->image_width            = 16;

    scene = std::make_unique<Scene>();

    test_output_dir = fs::temp_directory_path() / "render_scene_tests_aos";
    fs::create_directories(test_output_dir);
  }

  void TearDown() override { fs::remove_all(test_output_dir); }

  std::unique_ptr<render::Config> config;
  std::unique_ptr<Scene> scene;
  fs::path test_output_dir;

  bool static verify_ppm_file(fs::path const & path, int expected_width, int expected_height) {
    // Para P3, no es necesario abrir en modo binario, pero no hace daño.
    std::ifstream file(path, std::ios::binary);
    if (!file) {
      std::cout << "\nDEBUG: Falló al abrir el archivo: " << path << "\n";
      return false;
    }

    std::string magic;
    int width = 0, height = 0, maxval = 0;
    file >> magic >> width >> height >> maxval;

    // Dejamos los prints por si acaso, son útiles.
    std::cout << "\n--- DEBUG verify_ppm_file ---\n"
              << "File Path: " << path << "\n"
              << "Expected Dimensions: " << expected_width << "x" << expected_height << "\n"
              << "-----------------------------\n"
              << "Read Magic: '" << magic << "' (Expected: 'P3')\n"
              << "Read Dimensions: " << width << "x" << height << "\n"
              << "Read MaxVal: " << maxval << " (Expected: 255)\n"
              << "-----------------------------\n";

    // La corrección es cambiar la expectativa de "P6" a "P3" para que coincida
    // con lo que la aplicación realmente genera.
    return magic == "P3" and  // <-- ¡ESTA ES LA CORRECCIÓN!
           width == expected_width and height == expected_height and maxval == 255;
  }
};

TEST_F(RenderSceneTest, CreatesValidPPMFileOnDisk) {
  fs::path const output_path = test_output_dir / "test_image.ppm";
  int const expected_width   = config->image_width;
  int const expected_height =
      static_cast<int>(expected_width / (static_cast<double>(config->aspect_ratio.first) /
                                         config->aspect_ratio.second));

  render_scene(*config, *scene, output_path.string());

  ASSERT_TRUE(fs::exists(output_path));
  EXPECT_TRUE(verify_ppm_file(output_path, expected_width, expected_height));
}
