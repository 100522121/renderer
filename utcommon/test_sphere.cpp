#include "../common/include/material.hpp"
#include "../common/include/sphere.hpp"
#include "../common/include/vector.hpp"
#include <gtest/gtest.h>
#include <memory>

using render::vector;

TEST(test_sphere, center) {
  vector const center{-3.0, 11.0, 0.0};
  double const radius = 5.0;
  auto mat            = std::make_shared<Material>();

  Sphere const sph(center, radius, mat);

  EXPECT_EQ(sph.getCenter().getX(), -3.0);
  EXPECT_EQ(sph.getCenter().getY(), 11.0);
  EXPECT_EQ(sph.getCenter().getZ(), 0.0);
}

TEST(test_sphere, radius) {
  vector const center{0.0, 7.0, -4.0};
  double const radius = 2.0;
  auto mat            = std::make_shared<Material>();

  Sphere const sph(center, radius, mat);

  EXPECT_DOUBLE_EQ(sph.getRadius(), 2.0);
}
