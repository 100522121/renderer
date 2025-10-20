#include "../common/include/material.hpp"
#include "../common/include/ray.hpp"
#include "../common/include/vector.hpp"
#include <cmath>  // para std::sqrt
#include <gtest/gtest.h>
#include <stdexcept>

using render::vector;

// ---------- Material Matte
TEST(test_matte, reflectance) {
  vector const refl{0.1, 0.2, 0.3};
  Matte const matte(refl);

  EXPECT_DOUBLE_EQ(matte.getReflectance().getX(), 0.1);
  EXPECT_DOUBLE_EQ(matte.getReflectance().getY(), 0.2);
  EXPECT_DOUBLE_EQ(matte.getReflectance().getZ(), 0.3);
}

TEST(test_matte, invalid_reflectance) {
  vector const refl{0.01, 0.10, 1.00};
  Matte matte(refl);

  EXPECT_THROW(matte.setReflectance(render::vector{-0.1, 0.5, 0.5}), std::invalid_argument);
  EXPECT_THROW(matte.setReflectance(render::vector{0.5, 1.5, 0.5}), std::invalid_argument);
}

// ---------- Material Metal
TEST(test_metal, reflectance) {
  vector const refl{0.4, 0.5, 0.6};
  Metal const metal(refl, 1.5);

  EXPECT_DOUBLE_EQ(metal.getReflectance().getX(), 0.4);
  EXPECT_DOUBLE_EQ(metal.getReflectance().getY(), 0.5);
  EXPECT_DOUBLE_EQ(metal.getReflectance().getZ(), 0.6);
}

TEST(test_metal, invalid_reflectance) {
  vector const refl{0.4, 0.5, 0.6};
  Metal metal(refl, 1.5);

  EXPECT_THROW(metal.setReflectance(vector{-0.1, 0.5, 0.5}), std::invalid_argument);
  EXPECT_THROW(metal.setReflectance(vector{0.5, 1.5, 0.5}), std::invalid_argument);
}

TEST(test_metal, diffusion) {
  vector const refl{0.4, 0.5, 0.6};
  Metal const metal(refl, 1.5);

  EXPECT_DOUBLE_EQ(metal.getDiffusion(), 1.5);
}

TEST(test_metal, scatter_perfect_reflection) {
  // TC01: El material refleja sin difusion (difusion de 0)
  vector const refl{0.8, 0.8, 0.8};
  Metal const metal(refl, 0.0);  // sin difusión

  Ray const incoming({0.0, 0.0, 0.0}, {0.0, 0.0, -1.0});
  vector const inter_point{0.0, 0.0, 0.0};
  vector const inter_norm{0.0, 0.0, 1.0};

  Ray const scattered = metal.scatter(incoming, inter_point, inter_norm);

  EXPECT_NEAR(scattered.getDirection().getX(), 0.0, 1e-8);
  EXPECT_NEAR(scattered.getDirection().getY(), 0.0, 1e-8);
  EXPECT_NEAR(scattered.getDirection().getZ(), 1.0, 1e-8);
}

TEST(test_metal, scatter_with_fuzz) {
  // TC02: Probamos con algo de difusión
  vector const refl{0.9, 0.9, 0.9};
  Metal const metal(refl, 0.5);  // con algo de difusión

  Ray const incoming({0.0, 0.0, 0.0}, {1.0, 0.0, -1.0});
  vector const inter_point{0.0, 0.0, 0.0};
  vector const inter_norm{0.0, 0.0, 1.0};

  Ray const scattered = metal.scatter(incoming, inter_point, inter_norm);

  double const dx  = scattered.getDirection().getX();
  double const dy  = scattered.getDirection().getY();
  double const dz  = scattered.getDirection().getZ();
  double const len = std::sqrt(dx * dx + dy * dy + dz * dz);

  EXPECT_GT(len, 0.0);
}

// ---------- Material Refractive
TEST(test_refractive, refraction) {
  Refractive const refr(1.5);

  EXPECT_DOUBLE_EQ(refr.getRefraction(), 1.5);
}

TEST(test_refractive, scatter_perpendicular) {  // Rayo perpendicular
  Refractive const refr(1.5);
  Ray const incoming_ray({0, 0, 0}, {0, 0, 1});
  vector const inter_point{0, 0, 1};
  vector const inter_norm{0, 0, 1};

  Ray const scattered = refr.scatter(incoming_ray, inter_point, inter_norm);

  EXPECT_NEAR(scattered.getDirection().getX(), 0.0, 1e-8);
  EXPECT_NEAR(scattered.getDirection().getY(), 0.0, 1e-8);
  EXPECT_NEAR(scattered.getDirection().getZ(), -1.0, 1e-8);
}

TEST(test_refractive, scatter_oblique) {  // Rayo oblicuo
  Refractive const refr(1.5);
  Ray const incoming_ray({0, 0, 0}, {1, 0, -1});
  vector const inter_point{0, 0, 0};
  vector const inter_norm{0, 0, 1};

  Ray const scattered = refr.scatter(incoming_ray, inter_point, inter_norm);

  double const len = std::sqrt(scattered.getDirection().getX() * scattered.getDirection().getX() +
                               scattered.getDirection().getY() * scattered.getDirection().getY() +
                               scattered.getDirection().getZ() * scattered.getDirection().getZ());

  EXPECT_GT(len, 0.0);
}

TEST(test_refractive, total_internal_reflection) {  // Rayo muy oblicuo, caso 1
  Refractive const refr(1.5);
  Ray const incoming_ray({0, 0, 0}, {0.99, 0, -0.1});
  vector const inter_point{0, 0, 0};
  vector const inter_norm{0, 0, 1};

  Ray const scattered = refr.scatter(incoming_ray, inter_point, inter_norm);

  double const len = std::sqrt(scattered.getDirection().getX() * scattered.getDirection().getX() +
                               scattered.getDirection().getY() * scattered.getDirection().getY() +
                               scattered.getDirection().getZ() * scattered.getDirection().getZ());

  EXPECT_GT(len, 0.0);
  EXPECT_LT(scattered.getDirection().getZ(), 0.0);  // Componente Z opuesta
}
