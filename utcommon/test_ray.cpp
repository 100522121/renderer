#include "../common/include/ray.hpp"
#include "../common/include/vector.hpp"
#include <gtest/gtest.h>

using render::vector;

TEST(test_ray, origin) {
  vector const origin{0.0, -1.0, 2.0};
  vector const direction{-3.0, 4.0, 0.0};

<<<<<<< HEAD
  const Ray r(origin, direction);
=======
  Ray const r(origin, direction);
>>>>>>> b887619 (colison rayo-cilindro + tests)

  EXPECT_EQ(r.getOrigin().getX(), 0.0);
  EXPECT_EQ(r.getOrigin().getY(), -1.0);
  EXPECT_EQ(r.getOrigin().getZ(), 2.0);
}

TEST(test_ray, direction) {
  vector const origin{0.0, -1.0, 2.0};
  vector const direction{-3.0, 4.0, 0.0};

<<<<<<< HEAD
  const Ray r(origin, direction);
=======
  Ray const r(origin, direction);
>>>>>>> b887619 (colison rayo-cilindro + tests)

  EXPECT_EQ(r.getDirection().getX(), -3.0);
  EXPECT_EQ(r.getDirection().getY(), 4.0);
  EXPECT_EQ(r.getDirection().getZ(), 0.0);
}
