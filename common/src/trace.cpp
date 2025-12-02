#include "vector.hpp"
#include "ray.hpp"
#include "scene.hpp"
#include "trace.hpp"
#include "../include/material.hpp"
#include "../include/scene.hpp" // Ensure Scene is properly included if it defines render::vector

// Using declaration is fine in .cpp
using render::vector;

// Pass Ray, Scene, and TraceParams by const reference.
// This is crucial for performance as it avoids copying these potentially large objects.
// `Scene` is particularly important here, as copying it could be very expensive.
vector trace(const Ray& ray, const Scene& scene, int depth, const TraceParams& p) noexcept {
    if (depth <= 0) { return {0.0, 0.0, 0.0}; }
    // Initialize ray_hit. 'closest_t' is a clearer name for 'closest'.
    ray_hit rec{};
    bool hit_anything = false;
    double closest_t = p.t_max;

    // Loop over objects: This is the primary bottleneck for scenes with many objects.
    // For now, we keep the linear scan, but a BVH would replace this entirely.
    // Iterating over `const auto& obj` avoids copying `shared_ptr`.
    for (const auto& obj : scene.objects) [[likely]] {
        ray_hit tmp_rec{}; // Temporary hit record, re-initialized each iteration.
        // Virtual call `obj->intersect()`: Cannot be avoided without major architectural changes (e.g., using `std::variant`).
        if (obj->intersect(ray, p.t_min, closest_t, tmp_rec)) {
            // Update closest_t and the main hit record.
            // Direct assignment `rec = tmp_rec` is typically very efficient for structs.
            // `std::move` might generate identical code or be slightly less readable here.
            hit_anything = true;
            closest_t = tmp_rec.t;
            rec = tmp_rec;
        }
    }

    if (hit_anything and rec.material) {
        vector attenuation;
        Ray scattered_ray({}, {}); // Explicitly initializing the scattered ray.

        // Virtual call `rec.material->scatter()`: Another point of dynamic dispatch.
        if (rec.material->scatter(ray, rec, attenuation, scattered_ray)) {
            // Recursive call. `hadamard` is already optimal.
            return hadamard(attenuation, trace(scattered_ray, scene, depth - 1, p));
        }
        // If `scatter` returns false, the ray was absorbed.
        return {0.0, 0.0, 0.0};
    }

    // If no hit, or hit with null material, return background.
    // This `else` implicitly handles the `!rec.material` case if `hit_anything` is true.
    return background_color(ray, p);
}