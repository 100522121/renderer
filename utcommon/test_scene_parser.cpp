#include "parser_exception.hpp"  // Tus excepciones
#include "scene.hpp"
#include "scene_parser.hpp"
#include "gtest/gtest.h"
#include <sstream>  // Para simular el contenido del archivo
#include <string>

// Tests del scene parser

// TC00: Fichero inexistente -> debe lanzar OpenExcep
TEST(SceneParserTest, TC00_ThrowsOnMissingSceneFile) {
  // nombre improbable para evitar colisiones con archivos reales en el repo
  std::string const filename = "__no_such_scene_file_e3f4a1c2__.txt";
  ASSERT_THROW(SceneParser::parse_file(filename), OpenExcep);
}

// TC01: Parametros validos y todo ordenado
TEST(SceneParserTest, TC01_HandlesValidSceneInOrder) {
  std::string const scene_content = "matte: mat1 0.1 0.2 0.3\n"
                                    "metal: met1 0.4 0.5 0.6 1.5\n"
                                    "refractive: ref1 1.5\n"
                                    "sphere: 1 2 3 4.5 mat1\n"
                                    "cylinder: 5 6 7 8.9 1 0 0 met1";

  std::stringstream stream(scene_content);

  ASSERT_NO_THROW({
    Scene const scene = SceneParser::parse_stream(stream);
    ASSERT_EQ(scene.materials.size(), 3);
    ASSERT_EQ(scene.objects.size(), 2);
  });
}

// tc02: Todo válido pero en desorden
TEST(SceneParserTest, TC02_HandlesValidSceneOutOfOrder) {
  std::string const scene_content = "matte: mat1 0.1 0.2 0.3\n"
                                    "sphere: 1 2 3 4.5 mat1\n"
                                    "metal: met1 0.4 0.5 0.6 1.5";
  std::stringstream stream(scene_content);

  ASSERT_NO_THROW({
    Scene const scene = SceneParser::parse_stream(stream);
    ASSERT_EQ(scene.materials.size(), 2);
    ASSERT_EQ(scene.objects.size(), 1);
  });
}

// TC03: Etiqueta inicial inválida
TEST(SceneParserTest, TC03_ThrowsOnInvalidTag) {
  std::string const scene_content = "triangle: 1 2 3";
  std::stringstream stream(scene_content);

  ASSERT_THROW(SceneParser::parse_stream(stream), unknownEntity);
  // Ahora arriba queremos una excepción
}

// TC04: Cilindro con parámetros de menos
TEST(SceneParserTest, TC04_ThrowsOnInsufficientCylinderParams) {
  std::string const scene_content = "matte: met1 1 1 1\n"
                                    "cylinder: 5 6 met1";
  std::stringstream stream(scene_content);

  ASSERT_THROW(SceneParser::parse_stream(stream), LittleParameters);
}

// TC05: Esfera con parámetros de menos
TEST(SceneParserTest, TC05_ThrowsOnInsufficientSphereParams) {
  std::string const scene_content = "matte: mat1 1 1 1\n"
                                    "sphere: 1 2 3 mat1";
  std::stringstream stream(scene_content);
  ASSERT_THROW(SceneParser::parse_stream(stream), LittleParameters);
}

// TC06: Cilindro con parametros de mas
TEST(SceneParserTest, TC06_ThrowsOnExcessiveCylinderParams) {
  std::string const scene_content = "matte: met1 1 1 1\n"
                                    "cylinder: 5 6 7 8.9 1 0 0 extra met1";
  std::stringstream stream(scene_content);

  ASSERT_THROW(SceneParser::parse_stream(stream), ExcessiveParameters);
}

// TC07: Esfera con parametros de mas
TEST(SceneParserTest, TC07_ThrowsOnExcessiveSphereParams) {
  std::string const scene_content = "matte: mat1 1 1 1\n"
                                    "sphere: 1 2 3 2 mat1 extra";
  std::stringstream stream(scene_content);

  ASSERT_THROW(SceneParser::parse_stream(stream), ExcessiveParameters);
}

// TC08: Material repetido ya de antes
TEST(SceneParserTest, TC08_ThrowsOnRepeatedMaterialName) {
  std::string const scene_content = "matte: mat1 0.1 0.2 0.3\n"
                                    "metal: mat1 0.4 0.5 0.6 1.0";
  std::stringstream stream(scene_content);

  ASSERT_THROW(SceneParser::parse_stream(stream), RepeatedName);
}

// TC09: Material inexistente
TEST(SceneParserTest, TC09_ThrowsOnMissingMaterial) {
  std::string const scene_content = "sphere: 1 2 3 4.5 material_desconocido";
  std::stringstream stream(scene_content);

  ASSERT_THROW(SceneParser::parse_stream(stream), MissingMaterial);
}
