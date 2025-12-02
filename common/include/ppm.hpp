// Archivo hpp para decalarar de archivo PPM a CREAR
#ifndef PPM_HPP_
#define PPM_HPP_
#include <string>
#include <vector>

struct Color {
  // añadimos color aunque podríamos usar un vector, porque
  // el vector usa coma flotante e int será más rápido.
  int r;
  int g;
  int b;
};

struct ImagePPM {
  int width  = 0;
  int height = 0;
  std::vector<Color> pixels;  // pixeles en un vector
};

void save_ppm(std::string const & file, ImagePPM const & image);
#endif
