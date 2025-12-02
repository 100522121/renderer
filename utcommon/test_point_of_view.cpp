#include "../common/include/point_of_view.hpp"
#include "../common/include/vector.hpp"
#include <gtest/gtest.h>

using render::vector;

// ---------- Geometría del punto de vista
TEST(test_pov, position) {
  PointOfView::Params params;
  params.position = vector(1.0, 2.0, 3.0);  // valor distinto al default
  PointOfView const pov(params);

  EXPECT_EQ(pov.position.getX(), 1.0);
  EXPECT_EQ(pov.position.getY(), 2.0);
  EXPECT_EQ(pov.position.getZ(), 3.0);
}

TEST(test_pov, target) {
  PointOfView::Params params;
  params.target = vector(5.0, -2.0, 1.5);  // valor distinto al default
  PointOfView const pov(params);

  EXPECT_EQ(pov.target.getX(), 5.0);
  EXPECT_EQ(pov.target.getY(), -2.0);
  EXPECT_EQ(pov.target.getZ(), 1.5);
}

TEST(test_pov, north) {
  PointOfView::Params params;
  params.north = vector(0.0, 1.0, 0.0);  // ejemplo: norte “arriba” en Y
  PointOfView const pov(params);

  EXPECT_EQ(pov.north.getX(), 0.0);
  EXPECT_EQ(pov.north.getY(), 1.0);
  EXPECT_EQ(pov.north.getZ(), 0.0);
}

TEST(test_pov, FOV) {
  PointOfView::Params params;
  params.fov = 60.0;
  PointOfView const pov(params);

  EXPECT_DOUBLE_EQ(pov.fov, 60.0);
}

// ---------- Generación de números aleatorios
TEST(test_pov, seed) {
  PointOfView::Params params;
  params.seed = 123;
  PointOfView const pov(params);

  EXPECT_EQ(pov.seed, 123);
}

// ---------- Imagen a generar
TEST(test_pov, aspectRatio) {
  PointOfView::Params params;
  params.aspect = {16, 9};
  PointOfView const pov(params);

  EXPECT_EQ(pov.aspect.first, 16);
  EXPECT_EQ(pov.aspect.second, 9);
}

TEST(test_pov, width) {
  PointOfView::Params params;
  params.width = 2'000;
  PointOfView const pov(params);

  EXPECT_EQ(pov.width, 2'000);
}

TEST(test_pov, height) {
  PointOfView::Params params;
  params.width  = 1'920;
  params.aspect = {16, 9};
  PointOfView const pov(params);

  int const expectedHeight =
      static_cast<int>(params.width * params.aspect.second / params.aspect.first);
  EXPECT_EQ(pov.getHeight(), expectedHeight);
}

// ---------- Ventana de proyección
TEST(test_pov, projectionWindowSizes) {
  PointOfView::Params params;
  params.width  = 800;
  params.aspect = {4, 3};
  params.fov    = 90.0;
  PointOfView const pov(params);

  EXPECT_GT(pov.getHeight_p(), 0.0);
  EXPECT_GT(pov.getWidth_p(), 0.0);

  // Proporción width_p / height_p = width / height
  double const ratio         = pov.getWidth_p() / pov.getHeight_p();
  double const expectedRatio = static_cast<double>(params.width) / pov.getHeight();
  EXPECT_NEAR(ratio, expectedRatio, 1e-9);
}

TEST(test_pov, horizontalVerticalVectors) {
  PointOfView::Params const params;
  PointOfView const pov(params);

  vector const h = pov.getHorizontal();
  vector const v = pov.getVertical();

  // Magnitudes
  EXPECT_NEAR(h.magnitude(), pov.getWidth_p(), 1e-9);
  EXPECT_NEAR(v.magnitude(), pov.getHeight_p(), 1e-9);

  // Ortogonalidad
  EXPECT_NEAR(h.dot(v), 0.0, 1e-9);
}

TEST(test_pov, origin) {
  PointOfView::Params const params;
  PointOfView const pov(params);

  vector const expected =
      pov.position - (pov.position - pov.target) - 0.5 * (pov.getHorizontal() + pov.getVertical());
  vector const delta = pov.getOrigin() - expected;

  double const eps = 1e-9;
  EXPECT_NEAR(delta.getX(),
              (pov.getHorizontal() / pov.width + pov.getVertical() / pov.getHeight()).getX() * 0.5,
              eps);
  EXPECT_NEAR(delta.getY(),
              (pov.getHorizontal() / pov.width + pov.getVertical() / pov.getHeight()).getY() * 0.5,
              eps);
  EXPECT_NEAR(delta.getZ(),
              (pov.getHorizontal() / pov.width + pov.getVertical() / pov.getHeight()).getZ() * 0.5,
              eps);
}
