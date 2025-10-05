#ifndef VECTOR_HPP_
#define VECTOR_HPP_

#include <cmath>

namespace render {

  class vector {
  public:
    vector(double cx, double cy, double cz) : x{cx}, y{cy}, z{cz} { }

    [[nodiscard]] double magnitude() const;

    //...
  private:
    double x, y, z;
  };

}  // namespace render

#endif  // VECTOR_HPP_
