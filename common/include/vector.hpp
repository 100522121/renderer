#ifndef VECTOR_HPP_
#define VECTOR_HPP_

#include <cmath>
#include <iosfwd>

namespace render {

  class vector {
  public:
    vector();

    vector(double cx, double cy, double cz) : x{cx}, y{cy}, z{cz} { }

    [[nodiscard]] vector operator/(double s) const;
    vector & operator/=(double s);
    [[nodiscard]] double magnitude() const;
    [[nodiscard]] vector normalized() const;

    // getters para acceder a las coordenadas
    [[nodiscard]] double getX() const;
    [[nodiscard]] double getY() const;
    [[nodiscard]] double getZ() const;

    // atributos privados
  private:
    double x, y, z;
  };

  std::ostream & operator<<(std::ostream & os, vector const & v);
  vector operator*(double s, vector const & v);

}  // namespace render

#endif  // VECTOR_HPP_
