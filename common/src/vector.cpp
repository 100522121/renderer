#include "../include/vector.hpp"
#include <cmath>
#include <iostream>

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

  vector vector::operator-() const {
    return vector{-x, -y, -z};
  }

  vector vector::operator+(vector const & v) const {
    return vector{x + v.x, y + v.y, z + v.z};
  }

  vector vector::operator-(vector const & v) const {
    return vector{x - v.x, y - v.y, z - v.z};
  }

  vector vector::operator*(double s) const {
    return vector{x * s, y * s, z * s};
  }

  vector vector::operator/(double s) const {
    return vector{x / s, y / s, z / s};
  }

  vector & vector::operator+=(vector const & v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }

  vector & vector::operator-=(vector const & v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }

  vector & vector::operator*=(double s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }

  vector & vector::operator/=(double s) {
    x /= s;
    y /= s;
    z /= s;
    return *this;
  }

  double vector::magnitude() const {
    return std::sqrt(x * x + y * y + z * z);
  }

  double vector::length() const {
    return magnitude();
  }

  double vector::squared_magnitude() const {
    return x * x + y * y + z * z;
  }

  double vector::dot(vector const & v) const {
    return x * v.x + y * v.y + z * v.z;
  }

  vector vector::cross(vector const & v) const {
    return vector{y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x};
  }

  vector vector::normalized() const {
    double const m = magnitude();
    if (m == 0.0) {
      return vector{0.0, 0.0, 0.0};
    }
    return (*this) / m;
  }

  vector & vector::normalize_in_place() {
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

  vector vector::zero() {
    return vector{0.0, 0.0, 0.0};
  }

  vector vector::unit_x() {
    return vector{1.0, 0.0, 0.0};
  }

  vector vector::unit_y() {
    return vector{0.0, 1.0, 0.0};
  }

  vector vector::unit_z() {
    return vector{0.0, 0.0, 1.0};
  }

  std::ostream & operator<<(std::ostream & os, vector const & v) {
    os << "(" << v.getX() << "," << v.getY() << "," << v.getZ() << ")";
    return os;
  }

  vector operator*(double s, vector const & v) {
    return vector{v.getX() * s, v.getY() * s, v.getZ() * s};
  }

}  // namespace render
