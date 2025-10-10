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

  vector vector::operator/(double s) const {
    return vector{x / s, y / s, z / s};
  }

  double vector::magnitude() const {
    return std::sqrt(x * x + y * y + z * z);
  }

  vector vector::normalized() const {
    double const m = magnitude();
    if (m == 0.0) {
      return vector{0.0, 0.0, 0.0};
    }
    return (*this) / m;
  }
  
  //...

}  // namespace render
