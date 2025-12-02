#include "../common/include/vector.hpp"
#include <cmath>
#include <gtest/gtest.h>
#include <sstream>

using render::vector;

// Constructores y Getters
TEST(test_vector, constructors_getters) {
  vector const a;  // por defecto (0, 0, 0)
  EXPECT_DOUBLE_EQ(a.getX(), 0.0);
  EXPECT_DOUBLE_EQ(a.getY(), 0.0);
  EXPECT_DOUBLE_EQ(a.getZ(), 0.0);

  vector const b(1.5, -2.0, 3.0);
  EXPECT_DOUBLE_EQ(b.getX(), 1.5);
  EXPECT_DOUBLE_EQ(b.getY(), -2.0);
  EXPECT_DOUBLE_EQ(b.getZ(), 3.0);
}

// Magnitudes
TEST(test_vector, magnitude_length) {
  vector const v(3.0, 4.0, 0.0);
  EXPECT_DOUBLE_EQ(v.magnitude(), 5.0);
  EXPECT_DOUBLE_EQ(v.length(), 5.0);
  EXPECT_DOUBLE_EQ(v.squared_magnitude(), 25.0);
}

// Operaciones aritméticas
TEST(test_vector, arithmetic_ops) {
  vector const a(1.0, 2.0, 3.0);
  vector const b(4.0, 5.0, 6.0);
  vector const c = a + b;
  vector const d = b - a;
  vector const e = a * 2.0;
  vector const f = e / 2.0;

  EXPECT_DOUBLE_EQ(c.getX(), 5.0);
  EXPECT_DOUBLE_EQ(c.getY(), 7.0);
  EXPECT_DOUBLE_EQ(c.getZ(), 9.0);

  EXPECT_DOUBLE_EQ(d.getX(), 3.0);
  EXPECT_DOUBLE_EQ(d.getY(), 3.0);
  EXPECT_DOUBLE_EQ(d.getZ(), 3.0);

  EXPECT_DOUBLE_EQ(e.getX(), 2.0);
  EXPECT_DOUBLE_EQ(e.getY(), 4.0);
  EXPECT_DOUBLE_EQ(e.getZ(), 6.0);

  EXPECT_DOUBLE_EQ(f.getX(), 1.0);
  EXPECT_DOUBLE_EQ(f.getY(), 2.0);
  EXPECT_DOUBLE_EQ(f.getZ(), 3.0);
}

// In-place
TEST(test_vector, in_place_ops) {
  vector a(1.0, 2.0, 3.0);
  vector const b(1.0, 1.0, 1.0);

  a += b;
  EXPECT_DOUBLE_EQ(a.getX(), 2.0);
  EXPECT_DOUBLE_EQ(a.getY(), 3.0);
  EXPECT_DOUBLE_EQ(a.getZ(), 4.0);

  a -= b;
  EXPECT_DOUBLE_EQ(a.getX(), 1.0);
  EXPECT_DOUBLE_EQ(a.getY(), 2.0);
  EXPECT_DOUBLE_EQ(a.getZ(), 3.0);

  a *= 2.0;
  EXPECT_DOUBLE_EQ(a.getX(), 2.0);
  EXPECT_DOUBLE_EQ(a.getY(), 4.0);
  EXPECT_DOUBLE_EQ(a.getZ(), 6.0);

  a /= 2.0;
  EXPECT_DOUBLE_EQ(a.getX(), 1.0);
  EXPECT_DOUBLE_EQ(a.getY(), 2.0);
  EXPECT_DOUBLE_EQ(a.getZ(), 3.0);
}

// Dot y cross
TEST(test_vector, dot_cross) {
  vector const ex = vector::unit_x();
  vector const ey = vector::unit_y();
  vector const ez = vector::unit_z();

  EXPECT_DOUBLE_EQ(ex.dot(ey), 0.0);
  EXPECT_DOUBLE_EQ(ey.dot(ez), 0.0);
  EXPECT_DOUBLE_EQ(ex.dot(ex), 1.0);

  vector const c = ex.cross(ey);
  EXPECT_DOUBLE_EQ(c.getX(), 0.0);
  EXPECT_DOUBLE_EQ(c.getY(), 0.0);
  EXPECT_DOUBLE_EQ(c.getZ(), 1.0);
}

// Normalización
TEST(test_vector, normalize) {
  vector const a(3.0, 0.0, 0.0);
  vector const n = a.normalized();
  EXPECT_DOUBLE_EQ(n.getX(), 1.0);
  EXPECT_DOUBLE_EQ(n.getY(), 0.0);
  EXPECT_DOUBLE_EQ(n.getZ(), 0.0);

  vector z;  //(0,0,0)
  vector const nz = z.normalized();
  EXPECT_DOUBLE_EQ(nz.getX(), 0.0);
  EXPECT_DOUBLE_EQ(nz.getY(), 0.0);
  EXPECT_DOUBLE_EQ(nz.getZ(), 0.0);

  z.normalize_in_place();
  EXPECT_DOUBLE_EQ(z.getX(), 0.0);
  EXPECT_DOUBLE_EQ(z.getY(), 0.0);
  EXPECT_DOUBLE_EQ(z.getZ(), 0.0);
}

// Impresión y escalar*vector
TEST(test_vector, print_scalar) {
  vector const v(1.0, 2.0, 3.0);
  std::ostringstream oss;
  oss << v;
  EXPECT_EQ(oss.str(), "(1,2,3)");

  vector const r = 2.0 * v;
  EXPECT_DOUBLE_EQ(r.getX(), 2.0);
  EXPECT_DOUBLE_EQ(r.getY(), 4.0);
  EXPECT_DOUBLE_EQ(r.getZ(), 6.0);
}

TEST(test_vector, magnitude_zero) {
  render::vector const vec{0.0, 0.0, 0.0};
  EXPECT_EQ(vec.magnitude(), 0.0);
}

TEST(test_vector, magnitude_positive) {
  render::vector const vec{3.0, 4.0, 0.0};
  EXPECT_EQ(vec.magnitude(), 5.0);
}

// Tests con casos más "extremos"

TEST(test_vector, negative_values) {
  render::vector const a(-1.0, -2.0, -3.0);
  render::vector const b(1.0, 2.0, 3.0);
  render::vector const c = a + b;
  EXPECT_DOUBLE_EQ(c.getX(), 0.0);
  EXPECT_DOUBLE_EQ(c.getY(), 0.0);
  EXPECT_DOUBLE_EQ(c.getZ(), 0.0);
}

TEST(test_vector, division_by_zero) {
  render::vector const a(1.0, 2.0, 3.0);
  render::vector const b = a / 0.0;
  EXPECT_TRUE(std::isinf(b.getX()) or std::isnan(b.getX()));
}

TEST(test_vector, normalize_large_vector) {
  render::vector const b(1e9, 0.0, 0.0);
  render::vector const n = b.normalized();
  EXPECT_NEAR(n.getX(), 1.0, 1e-12);
  EXPECT_NEAR(n.getY(), 0.0, 1e-12);
  EXPECT_NEAR(n.getZ(), 0.0, 1e-12);
}

TEST(test_vector, normalize_small_vector) {
  render::vector const s(1e-12, 0.0, 0.0);
  render::vector const n = s.normalized();
  EXPECT_NEAR(n.getX(), 1.0, 1e-6);
  EXPECT_NEAR(n.getY(), 0.0, 1e-6);
  EXPECT_NEAR(n.getZ(), 0.0, 1e-6);
}
