#include "../common/include/material.hpp"
#include "../common/include/vector.hpp"
#include <gtest/gtest.h>
#include <stdexcept>

using render::vector;

// ---------- TESTS DE MATTE ----------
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

// ---------- TESTS DE METAL ----------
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

// ---------- TESTS DE REFRACTIVE ----------
TEST(test_refractive, refraction) {
  Refractive const refr(1.5);

  EXPECT_DOUBLE_EQ(refr.getRefraction(), 1.5);
}
