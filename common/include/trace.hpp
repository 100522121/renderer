#pragma once
#include "ray.hpp"
#include "ray_hit.hpp"
#include "scene.hpp"
#include "vector.hpp"
#include <cmath>
#include <limits>
#include <algorithm> // For std::clamp

struct TraceParams {
    // Making these const ensures they are not modified, enabling some compiler optimizations
    // and clearer intent.
    double t_min = 1e-3;
    double t_max = std::numeric_limits<double>::infinity();
    render::vector background_light{1.0, 1.0, 1.0}; // Added const
    render::vector background_dark{0.5, 0.7, 0.9};  // Added const
};

// These are already highly optimized and benefit from inline constexpr. No changes.
constexpr render::vector hadamard(const render::vector& a, const render::vector& b) noexcept {
    return {a.getX() * b.getX(), a.getY() * b.getY(), a.getZ() * b.getZ()};
}

// std::clamp is fine. The overhead is minimal. No changes.
constexpr render::vector mix(const render::vector& a, const render::vector& b, double t) noexcept {
    t = std::clamp(t, 0.0, 1.0);
    return (1.0 - t) * a + t * b;
}

// Pass TraceParams by const reference. No functional change to background_color itself,
// but ensures `p` isn't copied.
inline render::vector background_color(const Ray& ray, const TraceParams& p) noexcept {
    const auto unit_dir = ray.getDirection().normalized();
    const double t = 0.5 * (unit_dir.getY() + 1.0);
    return (1.0 - t) * p.background_light + t * p.background_dark;
}

// Function declaration updated to reflect const ref for TraceParams.
render::vector trace(const Ray& ray, const Scene& scene, int depth, const TraceParams& p = {}) noexcept;