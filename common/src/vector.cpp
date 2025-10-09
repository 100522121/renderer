#include "vector.hpp"

#include <cmath>

namespace render {

  vector::vector() : x{0.0}, y{0.0}, z{0.0} { }

  // getters
  double vector::getX() const {
    return x;
  }

  double vector::getY() const {
    return y;
  }

  double vector::getZ() const {
    return z;
  }

  double vector::magnitude() const {
    return std::sqrt(x * x + y * y + z * z);
  }

  //...

}  // namespace render
