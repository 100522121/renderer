#ifndef VECTOR_HPP_
#define VECTOR_HPP_

#include <cmath>
#include <ostream>

namespace render {

  class vector {
  public:
    // Constructores
    constexpr vector() noexcept : x{0.0}, y{0.0}, z{0.0} { }

    constexpr vector(double cx, double cy, double cz) noexcept : x{cx}, y{cy}, z{cz} { }

    // getters para acceder a las coordenadas
    [[nodiscard]] constexpr double getX() const noexcept { return x; }

    [[nodiscard]] constexpr double getY() const noexcept { return y; }

    [[nodiscard]] constexpr double getZ() const noexcept { return z; }

    // operaciones aritméticas (no lanzan excepciones en coma flotante)
    [[nodiscard]] constexpr vector operator-() const noexcept { return vector{-x, -y, -z}; }

    [[nodiscard]] constexpr vector operator+(vector const & v) const noexcept {
      return vector{x + v.x, y + v.y, z + v.z};
    }

    [[nodiscard]] constexpr vector operator-(vector const & v) const noexcept {
      return vector{x - v.x, y - v.y, z - v.z};
    }

    [[nodiscard]] constexpr vector operator*(double s) const noexcept {
      return vector{x * s, y * s, z * s};
    }

    [[nodiscard]] constexpr vector operator/(double s) const noexcept {
      return vector{x / s, y / s, z / s};
    }

    constexpr vector & operator+=(vector const & v) noexcept {
      x += v.x;
      y += v.y;
      z += v.z;
      return *this;
    }

    constexpr vector & operator-=(vector const & v) noexcept {
      x -= v.x;
      y -= v.y;
      z -= v.z;
      return *this;
    }

    constexpr vector & operator*=(double s) noexcept {
      x *= s;
      y *= s;
      z *= s;
      return *this;
    }

    constexpr vector & operator/=(double s) noexcept {
      x /= s;
      y /= s;
      z /= s;
      return *this;
    }

    [[nodiscard]] double magnitude() const noexcept { return std::sqrt(x * x + y * y + z * z); }

    [[nodiscard]] double length() const noexcept { return magnitude(); }

    [[nodiscard]] constexpr double squared_magnitude() const noexcept {
      return x * x + y * y + z * z;
    }

    [[nodiscard]] constexpr double dot(vector const & v) const noexcept {
      return x * v.x + y * v.y + z * v.z;
    }

    [[nodiscard]] constexpr vector cross(vector const & v) const noexcept {
      return vector{y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x};
    }

    [[nodiscard]] vector normalized() const noexcept {
      double const m = magnitude();
      if (m == 0.0) {
        return vector{0.0, 0.0, 0.0};
      }
      return (*this) / m;
    }

    vector & normalize_in_place() noexcept {
      double const m = magnitude();
      if (m != 0.0) {
        x /= m;
        y /= m;
        z /= m;
      } else {
        x = 0.0;
        y = 0.0;
        z = 0.0;
      }
      return *this;
    }

    // vectores usados frecuentemente que pueden resultar útiles
    [[nodiscard]] static constexpr vector zero() noexcept { return vector{0.0, 0.0, 0.0}; }

    [[nodiscard]] static constexpr vector unit_x() noexcept { return vector{1.0, 0.0, 0.0}; }

    [[nodiscard]] static constexpr vector unit_y() noexcept { return vector{0.0, 1.0, 0.0}; }

    [[nodiscard]] static constexpr vector unit_z() noexcept { return vector{0.0, 0.0, 1.0}; }

  private:
    double x, y, z;
  };

  // Operadores libres
  inline std::ostream & operator<<(std::ostream & os, vector const & v) {
    os << "(" << v.getX() << "," << v.getY() << "," << v.getZ() << ")";
    return os;
  }

  constexpr vector operator*(double s, vector const & v) noexcept {
    return vector{v.getX() * s, v.getY() * s, v.getZ() * s};
  }

}  // namespace render

#endif  // VECTOR_HPP_
