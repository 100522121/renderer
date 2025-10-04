#include <gtest/gtest.h>
#include "../common/include/ray.hpp"
#include "../common/include/vector.hpp"

using render::vector;

TEST(test_ray, origin) {
    const vector origin{0.0, -1.0, 2.0};
    const vector direction{-3.0, 4.0, 0.0};

    Ray r(origin, direction);

    EXPECT_EQ(r.getOrigin().getX(), 0.0);
    EXPECT_EQ(r.getOrigin().getY(), -1.0);
    EXPECT_EQ(r.getOrigin().getZ(), 2.0);
}

TEST(test_ray, direction) {
    const vector origin{0.0, -1.0, 2.0};
    const vector direction{-3.0, 4.0, 0.0};

    Ray r(origin, direction);

    EXPECT_EQ(r.getDirection().getX(), -3.0);
    EXPECT_EQ(r.getDirection().getY(), 4.0);
    EXPECT_EQ(r.getDirection().getZ(), 0.0);
}