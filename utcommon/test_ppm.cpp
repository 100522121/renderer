#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <string>
#include <vector>

#include "../common/include/ppm.hpp"

// test con uso de copilot, como se nos indicó en clase

namespace fs = std::filesystem;

// Test 1: genera una imagen PPM de 1x1 blanca y verifica el contenido del fichero.
// - Crea el directorio de salida "out/Testing" (está en .gitignore).
// - Construye una ImagePPM con un solo píxel blanco.
// - Llama a save_ppm y comprueba que no lanza excepciones.
// - Abre el fichero resultante y verifica las primeras líneas del formato PPM (P3, tamaño, max).
TEST(test_ppm, write_and_verify_test_1) {
  // primer test:
  std::string const outdir = "out/Testing";
  fs::create_directories(outdir);
  std::string const outpath = outdir + "/test_1.ppm";

  ImagePPM image;
  image.width  = 1;
  image.height = 1;
  image.pixels = {
    Color{255, 255, 255}
  };

  // should not throw
  EXPECT_NO_THROW(save_ppm(outpath, image));

  std::ifstream ifs(outpath);
  ASSERT_TRUE(ifs.is_open());

  std::string line;
  std::getline(ifs, line);
  EXPECT_EQ(line, "P3");
  std::getline(ifs, line);
  // ahora el formato es "altura anchura"
  EXPECT_EQ(line, std::to_string(image.height) + " " + std::to_string(image.width));
  std::getline(ifs, line);
  EXPECT_EQ(line, "255");
  std::getline(ifs, line);
  EXPECT_EQ(line, "255 255 255");
  ifs.close();
}

// Test 2: genera una imagen PPM de 2x2 con cuatro colores distintos y verifica todo el fichero.
// - Crea la imagen con 4 píxeles (rojo, verde, azul, gris).
// - Llama a save_ppm y verifica que el fichero existe y puede leerse.
// - Lee todas las líneas no vacías del fichero y comprueba que coinciden con lo esperado:
//   encabezado P3, dimensiones, valor máximo (255) y las cuatro líneas de color.
TEST(test_ppm, write_and_verify_test_2) {
  std::string const outdir = "out/Testing";
  fs::create_directories(outdir);
  std::string const outpath = outdir + "/test_2.ppm";

  ImagePPM image;
  image.width  = 2;
  image.height = 2;
  image.pixels = {
    Color{255,   0,   0},
    Color{  0, 255,   0},
    Color{  0,   0, 255},
    Color{128, 128, 128}
  };

  EXPECT_NO_THROW(save_ppm(outpath, image));

  std::ifstream ifs(outpath);
  ASSERT_TRUE(ifs.is_open());

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(ifs, line)) {
    if (!line.empty()) {
      lines.push_back(line);
    }
  }
  ifs.close();

  // header (3 lines) + 4 pixels
  EXPECT_EQ(static_cast<int>(lines.size()), 7);
  EXPECT_EQ(lines[0], "P3");
  // ahora el formato es "altura anchura"
  EXPECT_EQ(lines[1], std::to_string(image.height) + " " + std::to_string(image.width));
  EXPECT_EQ(lines[2], "255");
  EXPECT_EQ(lines[3], "255 0 0");
  EXPECT_EQ(lines[4], "0 255 0");
  EXPECT_EQ(lines[5], "0 0 255");
  EXPECT_EQ(lines[6], "128 128 128");
}
