#include "../include/trace.hpp"
#include "../include/material.hpp"
#include "../include/scene.hpp"

using render::vector;

vector trace(const Ray& ray, const Scene& scene, int depth, const TraceParams& p) noexcept {
    if (depth <= 0)
        return {0.0, 0.0, 0.0};

    ray_hit rec{};
    bool hit_anything = false;
    double closest = p.t_max;

    for (auto const& obj : scene.objects) [[likely]] {
        ray_hit tmp{};
        if (obj->intersect(ray, p.t_min, closest, tmp)) [[likely]] {
            hit_anything = true;
            closest = tmp.t;
            rec = std::move(tmp); // evita copias
        }
    }

    if (hit_anything && rec.material) {
        vector attenuation;
        Ray scattered({}, {});
        if (rec.material->scatter(ray, rec, attenuation, scattered))
            return hadamard(attenuation, trace(scattered, scene, depth - 1, p));
        return {0.0, 0.0, 0.0};
    }

    return background_color(ray, p);
}
