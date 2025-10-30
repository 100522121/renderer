#include "../include/vector.hpp"
#include <cmath>
#include <iostream>

namespace render {

  // --- Constructores ---
  vector::vector() noexcept : x(0.0), y(0.0), z(0.0) {}
  vector::vector(double cx, double cy, double cz) noexcept : x(cx), y(cy), z(cz) {}

  // --- Getters ---
  double vector::getX() const noexcept { return x; }
  double vector::getY() const noexcept { return y; }
  double vector::getZ() const noexcept { return z; }

  // --- Operadores aritméticos ---
  vector vector::operator-() const noexcept { return {-x, -y, -z}; }
  vector vector::operator+(const vector &v) const noexcept { return {x + v.x, y + v.y, z + v.z}; }
  vector vector::operator-(const vector &v) const noexcept { return {x - v.x, y - v.y, z - v.z}; }
  vector vector::operator*(double s) const noexcept { return {x * s, y * s, z * s}; }
  vector vector::operator/(double s) const noexcept { return {x / s, y / s, z / s}; }

  // --- Operadores compuestos ---
  vector &vector::operator+=(const vector &v) noexcept {
    x += v.x; y += v.y; z += v.z;
    return *this;
  }

  vector &vector::operator-=(const vector &v) noexcept {
    x -= v.x; y -= v.y; z -= v.z;
    return *this;
  }

  vector &vector::operator*=(double s) noexcept {
    x *= s; y *= s; z *= s;
    return *this;
  }

  vector &vector::operator/=(double s) noexcept {
    x /= s; y /= s; z /= s;
    return *this;
  }

  // --- Magnitudes ---
  double vector::squared_magnitude() const noexcept {
    return x * x + y * y + z * z;
  }

  double vector::magnitude() const noexcept {
    return std::sqrt(x * x + y * y + z * z);
  }

  double vector::length() const noexcept {
    return magnitude();
  }

  // --- Producto escalar / vectorial ---
  double vector::dot(const vector &v) const noexcept {
    return x * v.x + y * v.y + z * v.z;
  }

  vector vector::cross(const vector &v) const noexcept {
    return {y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x};
  }

  // --- Normalización ---
  vector vector::normalized() const noexcept {
    const double sq = squared_magnitude();
    if (sq == 0.0) { return {0.0, 0.0, 0.0}; }
    const double inv = 1.0 / std::sqrt(sq);
    return {x * inv, y * inv, z * inv};
  }

  vector &vector::normalize_in_place() noexcept {
    const double sq = squared_magnitude();
    if (sq == 0.0) {
      x = y = z = 0.0;
      return *this;
    }
    const double inv = 1.0 / std::sqrt(sq);
    x *= inv; y *= inv; z *= inv;
    return *this;
  }

  // --- Vectores comunes ---
  vector vector::zero() noexcept { return {0.0, 0.0, 0.0}; }
  vector vector::unit_x() noexcept { return {1.0, 0.0, 0.0}; }
  vector vector::unit_y() noexcept { return {0.0, 1.0, 0.0}; }
  vector vector::unit_z() noexcept { return {0.0, 0.0, 1.0}; }

  // --- Operadores externos ---
  std::ostream &operator<<(std::ostream &os, const vector &v) {
    os << "(" << v.x << "," << v.y << "," << v.z << ")";
    return os;
  }

  vector operator*(double s, const vector &v) noexcept {
    return {v.x * s, v.y * s, v.z * s};
  }

}  // namespace render
