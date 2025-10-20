#include "../common/include/cylinder.hpp"
#include "../common/include/material.hpp"
#include "../common/include/vector.hpp"
#include "ray.hpp"
#include "ray_hit.hpp"
#include <gtest/gtest.h>
#include <memory>

using render::vector;

TEST(test_cylinder, center) {
  vector const center{0.0, 1.0, -2.0};
  double const radius = 3.0;
  vector const axis{0.0, 0.0, 0.0};
  // Corrección: Usar una clase concreta como Matte en lugar de la abstracta Material
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});

  Cylinder const cyl(center, radius, mat, axis);

  EXPECT_EQ(cyl.getCenter().getX(), 0.0);
  EXPECT_EQ(cyl.getCenter().getY(), 1.0);
  EXPECT_EQ(cyl.getCenter().getZ(), -2.0);
}

TEST(test_cylinder, radius) {
  vector const center{0.0, 1.0, -2.0};
  double const radius = 5.0;
  vector const axis{0.0, 0.0, 0.0};
  // Corrección:
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});

  Cylinder const cyl(center, radius, mat, axis);

  EXPECT_DOUBLE_EQ(cyl.getRadius(), 5.0);
}

TEST(test_cylinder, axis) {
  vector const center{0.0, 0.0, 0.0};
  double const radius = 5.0;
  vector const axis{-1.0, 2.0, 10.0};
  // Corrección:
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});

  Cylinder const cyl(center, radius, mat, axis);

  EXPECT_EQ(cyl.getAxis().getX(), -1.0);
  EXPECT_EQ(cyl.getAxis().getY(), 2.0);
  EXPECT_EQ(cyl.getAxis().getZ(), 10.0);
}

TEST(test_cylinder, height) {
  vector const center{0.0, 0.0, 0.0};
  double const radius = 2.0;
  vector const axis{3.0, 4.0, 0.0};
  // Corrección:
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});

  Cylinder const cyl(center, radius, mat, axis);

  EXPECT_DOUBLE_EQ(cyl.getHeight(), 5.0);
}

TEST(test_cylinder, sup_vector) {
  vector const center{0.0, 0.0, 0.0};
  double const radius = 1.0;
  vector const axis{1.0, 0.0, 0.0};
  // Corrección:
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});

  Cylinder const cyl(center, radius, mat, axis);

  EXPECT_EQ(cyl.getSupVector().getX(), 1.0);
  EXPECT_EQ(cyl.getSupVector().getY(), 0.0);
  EXPECT_EQ(cyl.getSupVector().getZ(), 0.0);
}

TEST(test_cylinder, sup_point) {
  vector const center{0.0, 0.0, 0.0};
  double const radius = 1.0;
  vector const axis{0.0, 0.0, 2.0};
  // Corrección:
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});

  Cylinder const cyl(center, radius, mat, axis);

  EXPECT_DOUBLE_EQ(cyl.getSupPoint().getX(), 0.0);
  EXPECT_DOUBLE_EQ(cyl.getSupPoint().getY(), 0.0);
  EXPECT_DOUBLE_EQ(cyl.getSupPoint().getZ(), 1.0);
}

TEST(test_cylinder, inf_vector) {
  vector const center{0.0, 0.0, 0.0};
  double const radius = 1.0;
  vector const axis{1.0, 0.0, 0.0};
  // Corrección:
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});

  Cylinder const cyl(center, radius, mat, axis);

  EXPECT_EQ(cyl.getInfVector().getX(), -1.0);
  EXPECT_EQ(cyl.getInfVector().getY(), 0.0);
  EXPECT_EQ(cyl.getInfVector().getZ(), 0.0);
}

TEST(test_cylinder, inf_point) {
  vector const center{0.0, 0.0, 0.0};
  double const radius = 1.0;
  vector const axis{0.0, 0.0, 2.0};
  // Corrección:
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});

  Cylinder const cyl(center, radius, mat, axis);

  EXPECT_DOUBLE_EQ(cyl.getInfPoint().getX(), 0.0);
  EXPECT_DOUBLE_EQ(cyl.getInfPoint().getY(), 0.0);
  EXPECT_DOUBLE_EQ(cyl.getInfPoint().getZ(), -1.0);
}

TEST(test_cylinder, intersect_lateral) {
  vector const center{0.0, 0.0, 0.0};
  double const radius = 1.0;
  vector const axis{0.0, 0.0, 2.0};
  // Corrección:
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});
  Cylinder const cyl(center, radius, mat, axis);

  Ray const r({-5.0, 0.0, 0.0}, {1.0, 0.0, 0.0});
  ray_hit hit;
  bool const res = cyl.intersect(r, 0.001, 1000.0, hit);

  EXPECT_TRUE(res);
  EXPECT_NEAR(hit.t, 4.0, 1e-6);
  EXPECT_NEAR(hit.point.getX(), -1.0, 1e-6);
}

TEST(test_cylinder, intersect_top_cap) {
  vector const center{0.0, 0.0, 0.0};
  double const radius = 1.0;
  vector const axis{0.0, 0.0, 2.0};
  // Corrección:
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});
  Cylinder const cyl(center, radius, mat, axis);

  Ray const r({0.0, 0.0, 5.0}, {0.0, 0.0, -1.0});
  ray_hit hit;
  bool const res = cyl.intersect(r, 0.001, 1000.0, hit);

  EXPECT_TRUE(res);
  EXPECT_NEAR(hit.point.getZ(), 1.0, 1e-6);
  EXPECT_TRUE(hit.front_face);
}

TEST(test_cylinder, miss_caps_and_body) {
  vector const center{0.0, 0.0, 0.0};
  double const radius = 1.0;
  vector const axis{0.0, 0.0, 2.0};
  // Corrección:
  auto const mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});
  Cylinder const cyl(center, radius, mat, axis);

  Ray const r({0.0, 2.0, 5.0}, {0.0, 0.0, -1.0});
  ray_hit hit;
  bool const res = cyl.intersect(r, 0.001, 1000.0, hit);

  EXPECT_FALSE(res);
}
