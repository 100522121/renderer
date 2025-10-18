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
