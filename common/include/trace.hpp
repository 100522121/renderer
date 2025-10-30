#pragma once
#include "ray.hpp"
#include "ray_hit.hpp"
#include "scene.hpp"
#include "vector.hpp"
#include <cmath>
#include <limits>
#include <algorithm>

struct TraceParams {
    double t_min = 1e-3;
    double t_max = std::numeric_limits<double>::infinity();
    render::vector background_light{1.0, 1.0, 1.0};
    render::vector background_dark{0.5, 0.7, 0.9};
};

inline constexpr render::vector hadamard(const render::vector& a, const render::vector& b) noexcept {
    return {a.getX() * b.getX(), a.getY() * b.getY(), a.getZ() * b.getZ()};
}

inline constexpr render::vector mix(const render::vector& a, const render::vector& b, double t) noexcept {
    t = std::clamp(t, 0.0, 1.0);
    return (1.0 - t) * a + t * b;
}

inline render::vector background_color(const Ray& ray, const TraceParams& p = {}) noexcept {
    const auto unit_dir = ray.getDirection().normalized();
    const double t = 0.5 * (unit_dir.getY() + 1.0);
    return (1.0 - t) * p.background_light + t * p.background_dark;
}

render::vector trace(const Ray& ray, const Scene& scene, int depth, const TraceParams& p = {}) noexcept;
