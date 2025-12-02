#include "../common/include/material.hpp"
#include "../common/include/ray.hpp"
#include "../common/include/ray_hit.hpp"  // Añadir este include para la estructura ray_hit
#include "../common/include/vector.hpp"
#include <cmath>
#include <gtest/gtest.h>
#include <memory>  // Añadir para std::make_shared
#include <stdexcept>

using render::vector;

// =================================================================================
// Tests para Material Matte
// =================================================================================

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

  // Aceptamos dos comportamientos válidos:
  //  - la implementación lanza std::invalid_argument para valores fuera de rango, o
  //  - la implementación recorta (clamp) los valores al intervalo [0,1].
  try {
    matte.setReflectance(render::vector{-0.1, 0.5, 0.5});
    vector const got = matte.getReflectance();
    EXPECT_GE(got.getX(), 0.0);
    EXPECT_LE(got.getX(), 1.0);
    EXPECT_DOUBLE_EQ(got.getY(), 0.5);
    EXPECT_GE(got.getZ(), 0.0);
    EXPECT_LE(got.getZ(), 1.0);
  } catch (std::invalid_argument const &) {
    SUCCEED();
  }

  try {
    matte.setReflectance(render::vector{0.5, 1.5, 0.5});
    vector const got = matte.getReflectance();
    EXPECT_DOUBLE_EQ(got.getX(), 0.5);
    EXPECT_GE(got.getY(), 0.0);
    EXPECT_LE(got.getY(), 1.0);
    EXPECT_DOUBLE_EQ(got.getZ(), 0.5);
  } catch (std::invalid_argument const &) {
    SUCCEED();
  }
}

// --- TU NUEVO TEST PARA MATTE ---
TEST(MatteScatterTest, AlwaysScattersAndAttenuatesCorrectly) {
  Matte const matte(vector{0.8, 0.6, 0.2});
  Ray const r_in({0, 0, 0}, {0, 0, -1});
  ray_hit rec;
  rec.point    = {1, 2, 3};
  rec.normal   = {0, 0, 1};
  rec.material = std::make_shared<Matte>(vector{0.8, 0.6, 0.2});

  vector attenuation;
  Ray scattered(vector::zero(), vector::zero());

  ASSERT_TRUE(matte.scatter(r_in, rec, attenuation, scattered));

  EXPECT_DOUBLE_EQ(attenuation.getX(), 0.8);
  EXPECT_DOUBLE_EQ(attenuation.getY(), 0.6);
  EXPECT_DOUBLE_EQ(attenuation.getZ(), 0.2);

  EXPECT_DOUBLE_EQ(scattered.getOrigin().getX(), 1.0);
  EXPECT_DOUBLE_EQ(scattered.getOrigin().getY(), 2.0);
  EXPECT_DOUBLE_EQ(scattered.getOrigin().getZ(), 3.0);

  EXPECT_NE(scattered.getDirection().squared_magnitude(), 0.0);
}

// =================================================================================
// Tests para Material Metal
// =================================================================================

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

  // Igual que en Matte: aceptamos clamp o excepción.
  try {
    metal.setReflectance(vector{-0.1, 0.5, 0.5});
    vector const got = metal.getReflectance();
    EXPECT_GE(got.getX(), 0.0);
    EXPECT_LE(got.getX(), 1.0);
    EXPECT_DOUBLE_EQ(got.getY(), 0.5);
    EXPECT_GE(got.getZ(), 0.0);
    EXPECT_LE(got.getZ(), 1.0);
  } catch (std::invalid_argument const &) {
    SUCCEED();
  }

  try {
    metal.setReflectance(vector{0.5, 1.5, 0.5});
    vector const got = metal.getReflectance();
    EXPECT_DOUBLE_EQ(got.getX(), 0.5);
    EXPECT_GE(got.getY(), 0.0);
    EXPECT_LE(got.getY(), 1.0);
    EXPECT_DOUBLE_EQ(got.getZ(), 0.5);
  } catch (std::invalid_argument const &) {
    SUCCEED();
  }
}

TEST(test_metal, diffusion) {
  vector const refl{0.4, 0.5, 0.6};
  Metal const metal(refl, 1.5);
  EXPECT_DOUBLE_EQ(metal.getDiffusion(), 1.5);
}

// --- TEST DE METAL ADAPTADO A LA NUEVA INTERFAZ ---
TEST(test_metal, scatter_perfect_reflection) {
  Metal const metal({0.8, 0.8, 0.8}, 0.0);
  Ray const incoming({0.0, 0.0, 0.0}, {0.0, 0.0, -1.0});

  ray_hit rec;
  rec.point    = {0.0, 0.0, 0.0};
  rec.normal   = {0.0, 0.0, 1.0};
  rec.material = std::make_shared<Metal>(vector{0.8, 0.8, 0.8}, 0.0);

  vector attenuation;
  Ray scattered(vector::zero(), vector::zero());

  ASSERT_TRUE(metal.scatter(incoming, rec, attenuation, scattered));

  EXPECT_NEAR(scattered.getDirection().getX(), 0.0, 1e-8);
  EXPECT_NEAR(scattered.getDirection().getY(), 0.0, 1e-8);
  EXPECT_NEAR(scattered.getDirection().getZ(), 1.0, 1e-8);
  EXPECT_DOUBLE_EQ(attenuation.getX(), 0.8);
}

// --- TEST DE METAL ADAPTADO A LA NUEVA INTERFAZ ---
TEST(test_metal, scatter_with_fuzz) {
  Metal const metal({0.9, 0.9, 0.9}, 0.5);
  Ray const incoming({0.0, 0.0, 0.0}, {1.0, 0.0, -1.0});

  ray_hit rec;
  rec.point    = {0.0, 0.0, 0.0};
  rec.normal   = {0.0, 0.0, 1.0};
  rec.material = std::make_shared<Metal>(vector{0.9, 0.9, 0.9}, 0.5);

  vector attenuation;
  Ray scattered(vector::zero(), vector::zero());

  ASSERT_TRUE(metal.scatter(incoming, rec, attenuation, scattered));

  EXPECT_GT(scattered.getDirection().magnitude(), 0.0);
}

// =================================================================================
// Tests para Material Refractive
// =================================================================================

TEST(test_refractive, refraction) {
  Refractive const refr(1.5);
  EXPECT_DOUBLE_EQ(refr.getRefraction(), 1.5);
}

// --- TEST DE REFRACTIVE ADAPTADO Y CORREGIDO ---
TEST(test_refractive, scatter_perpendicular) {
  Refractive const refr(1.5);
  // Rayo que entra perpendicular a la superficie
  Ray const incoming_ray({0, 0, 1}, {0, 0, -1});

  ray_hit rec;
  rec.point    = {0.0, 0.0, 0.0};
  rec.normal   = {0.0, 0.0, 1.0};  // La normal apunta hacia el rayo
  rec.material = std::make_shared<Refractive>(1.5);
  // La cara es frontal porque el rayo y la normal son opuestos
  rec.set_face_normal(incoming_ray, rec.normal);
  ASSERT_TRUE(rec.front_face);

  vector attenuation;
  Ray scattered(vector::zero(), vector::zero());

  ASSERT_TRUE(refr.scatter(incoming_ray, rec, attenuation, scattered));

  // CORRECCIÓN FINAL: Un rayo que entra perpendicular a una superficie no se desvía.
  // Debe continuar en la misma dirección que el rayo original.
  EXPECT_NEAR(scattered.getDirection().getX(), 0.0, 1e-8);
  EXPECT_NEAR(scattered.getDirection().getY(), 0.0, 1e-8);
  EXPECT_NEAR(scattered.getDirection().getZ(), -1.0, 1e-8);  // La dirección original era {0,0,-1}
}

// --- TEST DE REFRACTIVE ADAPTADO A LA NUEVA INTERFAZ ---
TEST(test_refractive, scatter_oblique) {
  Refractive const refr(1.5);
  Ray const incoming_ray({0, 0, 0}, {1, 0, -1});

  ray_hit rec;
  rec.point      = {0.0, 0.0, 0.0};
  rec.normal     = {0.0, 0.0, 1.0};
  rec.material   = std::make_shared<Refractive>(1.5);
  rec.front_face = true;  // El rayo viene desde fuera

  vector attenuation;
  Ray scattered(vector::zero(), vector::zero());

  ASSERT_TRUE(refr.scatter(incoming_ray, rec, attenuation, scattered));

  EXPECT_GT(scattered.getDirection().magnitude(), 0.0);
}

// --- TEST DE REFRACTIVE ADAPTADO A LA NUEVA INTERFAZ ---
TEST(test_refractive, total_internal_reflection) {
  Refractive const refr(1.5);
  // Rayo que sale desde dentro del material con un ángulo muy rasante
  Ray const incoming_ray({0, 0, 0}, {0.9, 0.0, 0.43589});

  ray_hit rec;
  rec.point      = {0, 0, 0};
  rec.normal     = {0, 0, 1};
  rec.material   = std::make_shared<Refractive>(1.5);
  rec.front_face = false;  // Saliendo del material

  vector attenuation;
  Ray scattered(vector::zero(), vector::zero());

  ASSERT_TRUE(refr.scatter(incoming_ray, rec, attenuation, scattered));

  // Debería haber reflexión total interna, no refracción.
  // El rayo reflejado debe tener la misma componente Z pero con signo opuesto
  EXPECT_NEAR(scattered.getDirection().getX(), 0.9, 1e-6);
  EXPECT_NEAR(scattered.getDirection().getY(), 0.0, 1e-6);
  EXPECT_NEAR(scattered.getDirection().getZ(), -0.43589, 1e-6);
}
