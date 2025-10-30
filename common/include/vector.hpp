#ifndef VECTOR_HPP_
#define VECTOR_HPP_

#include <iosfwd>

namespace render {

  class vector {
  public:
    vector() noexcept;
    vector(double cx, double cy, double cz) noexcept;

    [[nodiscard]] double getX() const noexcept;
    [[nodiscard]] double getY() const noexcept;
    [[nodiscard]] double getZ() const noexcept;

    [[nodiscard]] vector operator-() const noexcept;
    [[nodiscard]] vector operator+(const vector &v) const noexcept;
    [[nodiscard]] vector operator-(const vector &v) const noexcept;
    [[nodiscard]] vector operator*(double s) const noexcept;
    [[nodiscard]] vector operator/(double s) const noexcept;

    vector &operator+=(const vector &v) noexcept;
    vector &operator-=(const vector &v) noexcept;
    vector &operator*=(double s) noexcept;
    vector &operator/=(double s) noexcept;

    [[nodiscard]] double squared_magnitude() const noexcept;
    [[nodiscard]] double magnitude() const noexcept;
    [[nodiscard]] double length() const noexcept;

    [[nodiscard]] double dot(const vector &v) const noexcept;
    [[nodiscard]] vector cross(const vector &v) const noexcept;

    [[nodiscard]] vector normalized() const noexcept;
    vector &normalize_in_place() noexcept;

    [[nodiscard]] static vector zero() noexcept;
    [[nodiscard]] static vector unit_x() noexcept;
    [[nodiscard]] static vector unit_y() noexcept;
    [[nodiscard]] static vector unit_z() noexcept;

    friend std::ostream &operator<<(std::ostream &os, const vector &v);
    friend vector operator*(double s, const vector &v) noexcept;

  private:
    double x, y, z;
  };

}  // namespace render

#endif
