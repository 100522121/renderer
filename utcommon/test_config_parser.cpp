#include "config_parser.hpp"
#include <cstdio>
#include <fstream>
#include <gtest/gtest.h>
#include <sstream>

TEST(ConfigParserTest, ParseFromStreamHandlesDefaultValues) {
  std::stringstream input("");
  auto const config = render::ConfigParser::parse(input);
  EXPECT_EQ(config.image_width, 1'920);
  EXPECT_DOUBLE_EQ(config.gamma, 2.2);
}

TEST(ConfigParserTest, ParseFromStreamParsesValidValues) {
  std::stringstream input("image_width: 800\ngamma: 1.8\n");
  auto const config = render::ConfigParser::parse(input);
  EXPECT_EQ(config.image_width, 800);
  EXPECT_DOUBLE_EQ(config.gamma, 1.8);
}

TEST(ConfigParserTest, ParseFromFileParsesValidFile) {
  char const * temp_filename = "temp_config_for_test.txt";
  {
    std::ofstream temp_file(temp_filename);
    ASSERT_TRUE(temp_file.is_open());
    temp_file << "image_width: 1024\n";
  }

  auto const config = render::ConfigParser::parse_from_file(temp_filename);

  EXPECT_EQ(config.image_width, 1'024);

  // CORRECCIÓN: Usar el valor de retorno de std::remove para eliminar la advertencia.
  // Se espera que la eliminación del archivo tenga éxito (retorno 0).
  EXPECT_EQ(std::remove(temp_filename), 0);
}

TEST(ConfigParserTest, LastValueOverridesPreviousKey) {
  std::stringstream input("gamma: 2.0\ngamma: 2.5\n");
  auto const config = render::ConfigParser::parse(input);
  EXPECT_DOUBLE_EQ(config.gamma, 2.5);
}

TEST(ConfigParserTest, IgnoresEmptyLinesAndComments) {
  std::stringstream input("\n# A comment\nimage_width: 500\n");
  auto const config = render::ConfigParser::parse(input);
  EXPECT_EQ(config.image_width, 500);
}

// Cubre todas las claves soportadas en una configuración válida
TEST(ConfigParserTest, ParseFromStreamParsesAllSupportedKeys) {
  std::stringstream input("aspect_ratio: 4 3\n"
                          "image_width: 640\n"
                          "field_of_view: 75\n"
                          "samples_per_pixel: 8\n"
                          "max_depth: 12\n"
                          "material_rng_seed: 111\n"
                          "ray_rng_seed: 222\n"
                          "background_dark_color: 0.1 0.2 0.3\n"
                          "background_light_color: 0.9 0.8 0.7\n"
                          "gamma: 2.4\n"
                          "camera_position: 1 2 3\n"
                          "camera_target: 4 5 6\n"
                          "camera_north: 0 1 0\n");

  auto const cfg = render::ConfigParser::parse(input);

  EXPECT_EQ(cfg.aspect_ratio.first, 4);
  EXPECT_EQ(cfg.aspect_ratio.second, 3);
  EXPECT_EQ(cfg.image_width, 640);
  EXPECT_DOUBLE_EQ(cfg.field_of_view, 75.0);
  EXPECT_EQ(cfg.samples_per_pixel, 8);
  EXPECT_EQ(cfg.max_depth, 12);
  EXPECT_EQ(cfg.material_rng_seed, 111U);
  EXPECT_EQ(cfg.ray_rng_seed, 222U);
  EXPECT_DOUBLE_EQ(cfg.background_dark_color.getX(), 0.1);
  EXPECT_DOUBLE_EQ(cfg.background_dark_color.getY(), 0.2);
  EXPECT_DOUBLE_EQ(cfg.background_dark_color.getZ(), 0.3);
  EXPECT_DOUBLE_EQ(cfg.background_light_color.getX(), 0.9);
  EXPECT_DOUBLE_EQ(cfg.background_light_color.getY(), 0.8);
  EXPECT_DOUBLE_EQ(cfg.background_light_color.getZ(), 0.7);
  EXPECT_DOUBLE_EQ(cfg.gamma, 2.4);
  EXPECT_DOUBLE_EQ(cfg.camera_position.getX(), 1.0);
  EXPECT_DOUBLE_EQ(cfg.camera_position.getY(), 2.0);
  EXPECT_DOUBLE_EQ(cfg.camera_position.getZ(), 3.0);
  EXPECT_DOUBLE_EQ(cfg.camera_target.getX(), 4.0);
  EXPECT_DOUBLE_EQ(cfg.camera_target.getY(), 5.0);
  EXPECT_DOUBLE_EQ(cfg.camera_target.getZ(), 6.0);
  EXPECT_DOUBLE_EQ(cfg.camera_north.getX(), 0.0);
  EXPECT_DOUBLE_EQ(cfg.camera_north.getY(), 1.0);
  EXPECT_DOUBLE_EQ(cfg.camera_north.getZ(), 0.0);
}

// Clave desconocida debe terminar el proceso con error
TEST(ConfigParserDeathTest, UnknownKeyCausesExit) {
  std::stringstream input("unknown_key: 1\n");
  ASSERT_DEATH({ (void) render::ConfigParser::parse(input); }, "Unknown configuration key");
}

// Validación: datos extra tras un valor deben terminar con error
TEST(ConfigParserDeathTest, ExtraDataAfterValueCausesExit) {
  std::stringstream input("gamma: 2.2 extra\n");
  ASSERT_DEATH(
      { (void) render::ConfigParser::parse(input); }, "Extra data after configuration value");
}

// Validación: rangos de color fuera de [0,1] no son válidos
TEST(ConfigParserDeathTest, BackgroundColorOutOfRangeCausesExit) {
  std::stringstream input("background_dark_color: -0.1 0.5 0.5\n");
  ASSERT_DEATH({ (void) render::ConfigParser::parse(input); }, "Invalid value for key");
}

// Validación: semilla de RNG no puede ser 0
TEST(ConfigParserDeathTest, RngSeedZeroCausesExit) {
  std::stringstream input("material_rng_seed: 0\n");
  ASSERT_DEATH({ (void) render::ConfigParser::parse(input); }, "Invalid value for key");
}
