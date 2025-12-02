#include "../common/include/material.hpp"
#include "../common/include/sphere.hpp"
#include "../common/include/vector.hpp"
#include "ray.hpp"
#include "ray_hit.hpp"
#include <gtest/gtest.h>
#include <memory>

using render::vector;

TEST(test_sphere, center) {
  vector const center{-3.0, 11.0, 0.0};
  double const radius = 5.0;
  // Corrección: Usar una clase concreta
  auto mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});

  Sphere const sph(center, radius, mat);

  EXPECT_EQ(sph.getCenter().getX(), -3.0);
  EXPECT_EQ(sph.getCenter().getY(), 11.0);
  EXPECT_EQ(sph.getCenter().getZ(), 0.0);
}

TEST(test_sphere, radius) {
  vector const center{0.0, 7.0, -4.0};
  double const radius = 2.0;
  // Corrección: Usar una clase concreta
  auto mat = std::make_shared<Matte>(vector{0.8, 0.8, 0.8});

  Sphere const sph(center, radius, mat);

  EXPECT_DOUBLE_EQ(sph.getRadius(), 2.0);
}

// Test para un rayo que no intersecta la esfera
TEST(SphereIntersectTest, RayMissesSphere) {
  auto mat = std::make_shared<Matte>(vector{0, 0, 0});
  Sphere const sph({0, 0, -5}, 1.0, mat);
  Ray const r({0, 0, 0}, {0, 1, 0});
  ray_hit hit;
  EXPECT_FALSE(sph.intersect(r, 0.001, 100.0, hit));
}

// Test para un rayo que intersecta la esfera desde fuera
TEST(SphereIntersectTest, RayHitsSphereFromOutside) {
  auto mat = std::make_shared<Matte>(vector{0, 0, 0});
  Sphere const sph({0, 0, -5}, 1.0, mat);
  Ray const r({0, 0, 0}, {0, 0, -1});
  ray_hit hit;

  ASSERT_TRUE(sph.intersect(r, 0.001, 100.0, hit));
  EXPECT_NEAR(hit.t, 4.0, 1e-6);
  EXPECT_NEAR(hit.point.getZ(), -4.0, 1e-6);
  EXPECT_TRUE(hit.front_face);
  EXPECT_NEAR(hit.normal.getZ(), 1.0, 1e-6);
}

// Test para un rayo que se origina dentro de la esfera
TEST(SphereIntersectTest, RayStartsInsideSphere) {
  auto mat = std::make_shared<Matte>(vector{0, 0, 0});
  Sphere const sph({0, 0, -5}, 1.0, mat);
  Ray const r({0, 0, -5}, {0, 0, -1});
  ray_hit hit;

  ASSERT_TRUE(sph.intersect(r, 0.001, 100.0, hit));
  EXPECT_NEAR(hit.t, 1.0, 1e-6);
  EXPECT_NEAR(hit.point.getZ(), -6.0, 1e-6);
  EXPECT_FALSE(hit.front_face);
  EXPECT_NEAR(hit.normal.getZ(), 1.0, 1e-6);
}
