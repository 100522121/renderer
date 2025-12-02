#include "create_ppm.hpp"
#include "ppm.hpp"
#include "structs.hpp"
#include <cstddef>  // Para size_t

namespace rendering {

  // Helper para crear imagen PPM desde SOA (r,g,b channels)
  ImagePPM create_ppm_from_soa(int width, int height, SOAChannels const & channels) {
    ImagePPM image;
    image.width  = width;
    image.height = height;
    image.pixels.reserve(channels.r->size());

    for (size_t i = 0; i < channels.r->size(); ++i) {
      image.pixels.push_back({static_cast<int>((*channels.r)[i]),
                              static_cast<int>((*channels.g)[i]),
                              static_cast<int>((*channels.b)[i])});
    }
    return image;
  }

}  // namespace rendering
