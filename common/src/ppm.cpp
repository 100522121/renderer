#include "ppm.hpp"
#include <fstream>  // para poder excribir
#include <stdexcept>
#include <string>

void save_ppm(std::string const & file, ImagePPM const & image) {
  // Función encargada de guardar la Imagen PPM en el archivo indicado.
  // pasar de struct a file
  // Primero vamos a validar los argumentos

  if (image.width <= 0 or image.height <= 0) {
    throw std::invalid_argument("Ancho o alto inválido");
  }
  if (file.empty()) {
    throw std::invalid_argument("No se introdujo archivo a crear");
  }
  // La validación de píxeles la meto mejor en el propio bucle de luego, explotamos localidad
  // Ahora que los parámetros son válidos, vamos a ver si dicho archivo existe
  std::ofstream file_out(file);  // abrir o crear en fileout la direccion file
  if (not file_out.is_open()) {
    throw std::runtime_error("No se pudo crear o abrir el archivo");
  }
  // Ahora escribimos en el archivo PPM
  file_out << "P3\n";
  file_out << image.width << " " << image.height << "\n";
  file_out << "255\n";
  // ahora la sucesion de lineas, y 1 por cada pixel
  for (Color const pixel : image.pixels) {
    if (pixel.r < 0 or
        pixel.r > 255 or
        pixel.g < 0 or
        pixel.g > 255 or
        pixel.b < 0 or
        pixel.b > 255)
    {
      throw std::invalid_argument("Valor de color inválido");
    }
    file_out << static_cast<int>(pixel.r) << " " << static_cast<int>(pixel.g) << " "
             << static_cast<int>(pixel.b) << "\n";
    // static cast para que nos ponga un numero y no el ascii
  }
  file_out.close();
}
