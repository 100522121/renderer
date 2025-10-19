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

// ---------- Material Refractive
TEST(test_refractive, refraction) {
  Refractive const refr(1.5);

  EXPECT_DOUBLE_EQ(refr.getRefraction(), 1.5);
}

TEST(test_refractive, scatter_perpendicular) {        // Rayo perpendicular
    const Refractive refr(1.5);
    const Ray incoming_ray({0, 0, 0}, {0, 0, 1});
    const vector inter_point{0, 0, 1};
    const vector inter_norm{0, 0, 1};

    const Ray scattered = refr.scatter(incoming_ray, inter_point, inter_norm);

    EXPECT_NEAR(scattered.getDirection().getX(), 0.0, 1e-8);
    EXPECT_NEAR(scattered.getDirection().getY(), 0.0, 1e-8);
    EXPECT_NEAR(scattered.getDirection().getZ(), -1.0, 1e-8);
}

TEST(test_refractive, scatter_oblique) {              // Rayo oblicuo
    const Refractive refr(1.5);
    const Ray incoming_ray({0, 0, 0}, {1, 0, -1});
    const vector inter_point{0, 0, 0};
    const vector inter_norm{0, 0, 1};

    const Ray scattered = refr.scatter(incoming_ray, inter_point, inter_norm);

    const double len = std::sqrt(
        scattered.getDirection().getX() * scattered.getDirection().getX() +
        scattered.getDirection().getY() * scattered.getDirection().getY() +
        scattered.getDirection().getZ() * scattered.getDirection().getZ()
    );

    EXPECT_GT(len, 0.0);
}

TEST(test_refractive, total_internal_reflection) {    // Rayo muy oblicuo, caso 1
    const Refractive refr(1.5);
    const Ray incoming_ray({0, 0, 0}, {0.99, 0, -0.1});  
    const vector inter_point{0, 0, 0};
    const vector inter_norm{0, 0, 1};

    const Ray scattered = refr.scatter(incoming_ray, inter_point, inter_norm);

    const double len = std::sqrt(
        scattered.getDirection().getX() * scattered.getDirection().getX() +
        scattered.getDirection().getY() * scattered.getDirection().getY() +
        scattered.getDirection().getZ() * scattered.getDirection().getZ()
    );

    EXPECT_GT(len, 0.0);
    EXPECT_LT(scattered.getDirection().getZ(), 0.0);  // Componente Z opuesta
}