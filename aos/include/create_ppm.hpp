#ifndef CREATE_PPM_HPP
#define CREATE_PPM_HPP

// Includes necesarios para la DECLARACIÓN de la función
#include "ppm.hpp"
#include "structs.hpp"

namespace rendering {

  // Esta es la declaración (el "prototipo") de la función.
  // Le dice a otros archivos que esta función existe.
  ImagePPM create_image(RenderContext const & ctx);

}  // namespace rendering

#endif  // CREATE_PPM_HPP
