#ifndef VECTOR_HPP_
#define VECTOR_HPP_

#include <cmath>
#include <iosfwd>

namespace render {

  class vector {
  public:
    vector();

    vector(double cx, double cy, double cz) : x{cx}, y{cy}, z{cz} { }

    // getters para acceder a las coordenadas
    [[nodiscard]] double getX() const;
    [[nodiscard]] double getY() const;
    [[nodiscard]] double getZ() const;

    // operaciones aritméticas
    [[nodiscard]] vector operator+(vector const & v) const;
    [[nodiscard]] vector operator-(vector const & v) const;
    [[nodiscard]] vector operator*(double s) const;
    [[nodiscard]] vector operator/(double s) const;

    vector & operator+=(vector const & v);
    vector & operator-=(vector const & v);
    vector & operator*=(double s);
    vector & operator/=(double s);

    vector(double cx, double cy, double cz) : x{cx}, y{cy}, z{cz} { }

    [[nodiscard]] vector operator/(double s) const;
    vector & operator/=(double s);
    [[nodiscard]] double magnitude() const;
    [[nodiscard]] double length() const;
    [[nodiscard]] double squared_magnitude() const;
    [[nodiscard]] double dot(vector const & v) const;
    [[nodiscard]] vector cross(vector const & v) const;
    [[nodiscard]] vector normalized() const;
    vector & normalize_in_place();

    // vectores usados frecuentemente que pueden resultar útiles
    [[nodiscard]] static vector zero();
    [[nodiscard]] static vector unit_x();
    [[nodiscard]] static vector unit_y();
    [[nodiscard]] static vector unit_z();

    // atributos privados
  private:
    double x, y, z;
  };

  std::ostream & operator<<(std::ostream & os, vector const & v);
  vector operator*(double s, vector const & v);

}  // namespace render

#endif  // VECTOR_HPP_
