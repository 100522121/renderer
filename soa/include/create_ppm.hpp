#ifndef CREATE_PPM_HPP
#define CREATE_PPM_HPP

#include "ppm.hpp"
#include "structs.hpp"

namespace rendering {

  // Helper para crear imagen PPM desde SOA (r,g,b channels)
  ImagePPM create_ppm_from_soa(int width, int height, SOAChannels const & channels);

}  // namespace rendering
#endif  // CREATE_PPM_HPP
