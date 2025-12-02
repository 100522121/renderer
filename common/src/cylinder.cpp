#include "../include/cylinder.hpp"
#include "../include/vector.hpp"
#include "ray.hpp"
#include "ray_hit.hpp"
#include <cmath>
#include <limits> // Necesario para std::numeric_limits
#include <memory>

using render::vector;

// --- Getters (ahora sí, todos declarados en el .hpp) ---
vector Cylinder::getAxis() const { return axis; }
double Cylinder::getHeight() const { return height; }
vector Cylinder::getSupPoint() const { return sup_point; }
vector Cylinder::getInfPoint() const { return inf_point; }

// Los métodos getSupVector() y getInfVector() se han movido a ser inline en el .hpp
// para simplificar el .cpp y aprovechar que son cálculos triviales.

// --- Funciones auxiliares en un espacio de nombres anónimo ---
namespace {

struct CylinderRayContext {
    vector ray_origin;
    vector ray_dir;
    vector cyl_center;
    vector axis_unit;
    double radius = 0.0;
    double half_height = 0.0;
    double t_min_current = 0.0;
    double t_max_current = 0.0;
};

  struct IntersectionData {
    double t = std::numeric_limits<double>::infinity();
    vector normal;
    bool has_hit = false;
  };

  void intersect_disk_plane(const vector& plane_point, const vector& plane_normal,
                            CylinderRayContext& ctx, IntersectionData& current_hit) {
    const double denom = ctx.ray_dir.dot(plane_normal);
    if (std::abs(denom) < 1e-6) {
      return;
    }

    const double t = (plane_point - ctx.ray_origin).dot(plane_normal) / denom;

    if (t < ctx.t_min_current or t >= ctx.t_max_current or t >= current_hit.t) {
      return;
    }

    const vector p = ctx.ray_origin + t * ctx.ray_dir;
    if ((p - plane_point).squared_magnitude() <= ctx.radius * ctx.radius) {
      current_hit.t        = t;
      current_hit.normal   = plane_normal;
      current_hit.has_hit  = true;
      ctx.t_max_current    = t;
    }
  }

  void intersect_finite_cylinder_body(CylinderRayContext& ctx, IntersectionData& current_hit) {
    const vector oc = ctx.ray_origin - ctx.cyl_center;
    const double oc_dot_axis = oc.dot(ctx.axis_unit);
    const double dir_dot_axis = ctx.ray_dir.dot(ctx.axis_unit);
    const double a = ctx.ray_dir.squared_magnitude() - dir_dot_axis * dir_dot_axis;
    if (a < 1e-6) { return; }

    const double b = 2.0 * (ctx.ray_dir.dot(oc) - dir_dot_axis * oc_dot_axis);
    const double c = oc.squared_magnitude() - oc_dot_axis * oc_dot_axis - ctx.radius * ctx.radius;
    const double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) {
      return;
    }
    const double sqrt_disc = std::sqrt(discriminant);
    const double t0 = (-b - sqrt_disc) / (2.0 * a);
    const double t1 = (-b + sqrt_disc) / (2.0 * a);

    for (double const t : {t0, t1}) {
      if (t <= ctx.t_min_current or t >= ctx.t_max_current or t >= current_hit.t) {
        continue;
      }
      const vector p             = ctx.ray_origin + t * ctx.ray_dir;
      const vector v_from_center = p - ctx.cyl_center;
      const double proj_dist     = v_from_center.dot(ctx.axis_unit);

      if (std::abs(proj_dist) <= ctx.half_height) {
        current_hit.t        = t;
        const vector center_proj = ctx.cyl_center + proj_dist * ctx.axis_unit;
        current_hit.normal   = (p - center_proj); // Se asume que set_face_normal lo normaliza.
        current_hit.has_hit  = true;
        ctx.t_max_current    = t;
      }
    }
  }

  void finalize_hit(ray_hit & hit, Ray const & r, IntersectionData const & result,
                    Cylinder const & cyl) {
    hit.t        = result.t;
    hit.point    = r.getOrigin() + result.t * r.getDirection();
    hit.material = cyl.getMaterial();
    hit.set_face_normal(r, result.normal);
  }

} // namespace

bool Cylinder::intersect(Ray const & r, double t_min, double t_max, ray_hit & hit) const {
  CylinderRayContext ctx{
    .ray_origin    = r.getOrigin(),
    .ray_dir       = r.getDirection(),
    .cyl_center    = center,
    .axis_unit     = axis,
    .radius        = radius,
    .half_height   = height * 0.5,
    .t_min_current = t_min,
    .t_max_current = t_max,
  };

  IntersectionData closest_hit_data;
  closest_hit_data.t = t_max;
  intersect_finite_cylinder_body(ctx, closest_hit_data);
  // Asegúrate de que los calls a intersect_disk_plane pasen el 'ctx' y 'closest_hit_data' correctos.
  // La base superior.
  intersect_disk_plane(sup_point, ctx.axis_unit, ctx, closest_hit_data);
  // La base inferior.
  intersect_disk_plane(inf_point, -ctx.axis_unit, ctx, closest_hit_data);

  if (closest_hit_data.has_hit) {
    finalize_hit(hit, r, closest_hit_data, *this);
    return true;
  }
  return false;
}