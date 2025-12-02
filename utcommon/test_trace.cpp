#include "../common/include/material.hpp"
#include "../common/include/object.hpp"
#include "../common/include/ray_hit.hpp"
#include "../common/include/scene.hpp"
#include "../common/include/trace.hpp"
#include "../common/include/vector.hpp"
#include <cmath>
#include <gtest/gtest.h>
#include <utility>  // para std::move
#include <memory>

using render::vector;

class MockHitObject : public Object {
public:
  explicit MockHitObject(std::shared_ptr<Material> m, render::vector n)
      : Object(vector{0, 0, 0}, 1.0, m), mat_(std::move(m)), normal_(n.normalized()) { }

  bool intersect(Ray const & r, double t_min, double t_max, ray_hit & rec) const override {
    (void) t_max;
    const double t = 1.0;
    if (t < t_min) {
      return false;
    }
    rec.t          = t;
    rec.point      = r.getOrigin() + r.getDirection() * t;
    rec.normal     = normal_;
    rec.material   = mat_;
    rec.front_face = (r.getDirection().dot(normal_) < 0.0);
    return true;
  }

private:
  std::shared_ptr<Material> mat_;
  render::vector normal_;
};

TEST(TraceTests, BackgroundUpDownGradient) {
  const Scene s;
  const TraceParams p;

  const Ray up(vector{0, 0, 0}, vector{0, 1, 0});
  const Ray down(vector{0, 0, 0}, vector{0, -1, 0});

  auto c_up   = background_color(up, p);
  auto c_down = background_color(down, p);

  // Degradado: arriba azul dark, abajo blanco light
  EXPECT_LT(c_up.getZ(), c_down.getZ());
  EXPECT_NEAR(c_up.getY(), 0.7, 0.3);
}

TEST(TraceTests, DepthZeroBlack) {
  const Scene s;
  const Ray r(vector{0, 0, 0}, vector{0, 1, 0});
  auto col = trace(r, s, 0);
  EXPECT_DOUBLE_EQ(col.getX(), 0.0);
  EXPECT_DOUBLE_EQ(col.getY(), 0.0);
  EXPECT_DOUBLE_EQ(col.getZ(), 0.0);
}

TEST(TraceTests, PerfectMetalReflection) {
  Scene s;
  auto m = std::make_shared<Metal>(vector{0.8, 0.6, 0.2}, 0.0);
  s.objects.push_back(std::make_unique<MockHitObject>(m, vector{0, 0, 1}));

  const Ray ray(vector{0, 0, 0}, vector{0, 0, -1});
  const TraceParams p;
  auto c = trace(ray, s, 5, p);
  EXPECT_GE(c.getX(), 0.0);
  EXPECT_LE(c.getX(), 1.0);
}

TEST(TraceTests, DiffuseMatteScatterGivesValidColor) {
  Scene s;
  auto m = std::make_shared<Matte>(vector{0.5, 0.5, 0.5});
  s.objects.push_back(std::make_unique<MockHitObject>(m, vector{0, 1, 0}));

  const Ray r(vector{0, 0, 0}, vector{0, -1, 0});
  auto col = trace(r, s, 10);
  EXPECT_GE(col.getX(), 0.0);
  EXPECT_LE(col.getX(), 1.0);
  EXPECT_GE(col.getY(), 0.0);
  EXPECT_LE(col.getY(), 1.0);
  EXPECT_GE(col.getZ(), 0.0);
  EXPECT_LE(col.getZ(), 1.0);
}

TEST(TraceTests, RefractiveMaterialValidScatter) {
  Scene s;
  auto m = std::make_shared<Refractive>(1.5);
  s.objects.push_back(std::make_unique<MockHitObject>(m, vector{0, 0, 1}));

  const Ray r(vector{0, 0, 0}, vector{0.5, 0, -1});
  auto col = trace(r, s, 3);
  EXPECT_FALSE(std::isnan(col.getX()));
  EXPECT_FALSE(std::isnan(col.getY()));
  EXPECT_FALSE(std::isnan(col.getZ()));
}

TEST(TraceTests, MaxDepthTerminatesRecursion) {
  Scene s;
  auto m = std::make_shared<Matte>(vector{0.9, 0.1, 0.1});
  s.objects.push_back(std::make_unique<MockHitObject>(m, vector{0, 0, 1}));

  const Ray r(vector{0, 0, 0}, vector{0, 0, -1});
  auto c = trace(r, s, 1);
  EXPECT_GE(c.getX(), 0.0);
  EXPECT_LE(c.getX(), 1.0);
}

TEST(TraceTests, MultipleObjectsMixedMaterials) {
  Scene s;
  s.objects.push_back(std::make_unique<MockHitObject>(
      std::make_shared<Matte>(vector{0.5, 0.7, 0.5}), vector{0, 1, 0}));
  s.objects.push_back(std::make_unique<MockHitObject>(
      std::make_shared<Metal>(vector{0.8, 0.6, 0.2}, 0.3), vector{0, 0, 1}));
  s.objects.push_back(
      std::make_unique<MockHitObject>(std::make_shared<Refractive>(1.3), vector{1, 0, 0}));

  const Ray r(vector{0, 0, 0}, vector{0.5, 0.5, -1});
  auto c = trace(r, s, 10);
  EXPECT_GE(c.getX(), 0.0);
  EXPECT_LE(c.getX(), 1.0);
  EXPECT_GE(c.getY(), 0.0);
  EXPECT_LE(c.getY(), 1.0);
  EXPECT_GE(c.getZ(), 0.0);
  EXPECT_LE(c.getZ(), 1.0);
}
