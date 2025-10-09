#include "../common/include/material.hpp"
#include "../common/include/vector.hpp"
#include <gtest/gtest.h>
#include <stdexcept>

using render::vector;

// ---------- TESTS DE MATTE ----------
TEST(test_matte, reflectancia) {
  vector const refl{0.1, 0.2, 0.3};
  Matte const matte(refl);

  EXPECT_DOUBLE_EQ(matte.getReflectancia().getX(), 0.1);
  EXPECT_DOUBLE_EQ(matte.getReflectancia().getY(), 0.2);
  EXPECT_DOUBLE_EQ(matte.getReflectancia().getZ(), 0.3);
}

TEST(test_matte, invalid_reflectancia) {
  vector const refl{0.01, 0.10, 1.00};
  Matte matte(refl);

  EXPECT_THROW(matte.setReflectancia(vector{-0.1, 0.5, 0.5}), std::invalid_argument);
  EXPECT_THROW(matte.setReflectancia(vector{0.5, 1.5, 0.5}), std::invalid_argument);
}

// ---------- TESTS DE METAL ----------
TEST(test_metal, reflectancia) {
  vector const refl{0.4, 0.5, 0.6};
  Metal const metal(refl, 1.5);

  EXPECT_DOUBLE_EQ(metal.getReflectancia().getX(), 0.4);
  EXPECT_DOUBLE_EQ(metal.getReflectancia().getY(), 0.5);
  EXPECT_DOUBLE_EQ(metal.getReflectancia().getZ(), 0.6);
}

TEST(test_metal, invalid_reflectancia) {
  vector const refl{0.4, 0.5, 0.6};
  Metal metal(refl, 1.5);

  EXPECT_THROW(metal.setReflectancia(vector{-0.1, 0.5, 0.5}), std::invalid_argument);
  EXPECT_THROW(metal.setReflectancia(vector{0.5, 1.5, 0.5}), std::invalid_argument);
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
