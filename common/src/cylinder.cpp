#include "../include/cylinder.hpp"
#include "../include/vector.hpp"
#include "ray.hpp"
#include "ray_hit.hpp"
#include <array>
#include <cmath>

using render::vector;

vector Cylinder::getAxis() const {
  return axis;
}

double Cylinder::getHeight() const {
  return height;
}

vector Cylinder::getSupVector() const {
  return sup_vector;
}

vector Cylinder::getSupPoint() const {
  return sup_point;
}

vector Cylinder::getInfVector() const {
  return inf_vector;
}

vector Cylinder::getInfPoint() const {
  return inf_point;
}

// --- Funciones auxiliares ---
namespace {

  // struct para manejar rayo y cilindro
  struct CylinderRayContext {
    vector ray_origin;    // origen del rayo
    vector ray_dir;       // dirección del rayo
    vector cyl_center;    // centro del cilindro
    vector axis_unit;     // eje del cilindro normalizado
    double radius = 0.0;  // radio del cilindro
    double t_min  = 0.0;  // mínimo t permitido
    double t_max  = 0.0;  // máximo t permitido (distancia más cercana hasta ahora)
    double t_hit  = 0.0;  // t de intersección encontrado
    vector hit_point;     // punto de intersección encontrado
  };

  // struct para representar cada base
  struct BasePlane {
    vector point;   // posición de la base
    vector normal;  // normal de la base
  };

  // funcion para la intersección con cilindro infinito
  bool intersect_infinite_cylinder(CylinderRayContext & ctx) {
    // vector de origen a centro del cilindro
    vector const oc             = ctx.ray_origin - ctx.cyl_center;
    vector const cross_dir_axis = ctx.ray_dir.cross(ctx.axis_unit);  // perpendicular rayo-eje
    vector const cross_oc_axis  = oc.cross(ctx.axis_unit);           // perpendicular oc-eje

    double const a            = cross_dir_axis.squared_magnitude();
    double const b            = 2.0 * cross_dir_axis.dot(cross_oc_axis);
    double const c            = cross_oc_axis.squared_magnitude() - ctx.radius * ctx.radius;
    double const discriminant = b * b - 4 * a * c;

    // Hay que mirar si tenemos la intersección en el limite del objeto cilindro
    if (discriminant < 0) {
      return false;
    }

    double const sqrt_disc = std::sqrt(discriminant);
    double const t         = (-b - sqrt_disc) / (2.0 * a);  // es la solucion más cercana

    if ((t < ctx.t_max) and (t > ctx.t_min)) {
      ctx.hit_point = ctx.ray_origin + ctx.ray_dir * t;  // nuestro punto de hit
      ctx.t_hit     = t;
      return true;
    }

    return false;
  }

  // funcion para la intersección con una base
  bool intersect_base(CylinderRayContext & ctx, BasePlane const & plane) {
    double const denom = plane.normal.dot(ctx.ray_dir);
    if (std::abs(denom) < 1e-8) {
      return false;
    }

    double const t = (plane.point - ctx.ray_origin).dot(plane.normal) / denom;

    if ((t < ctx.t_max) and (t > ctx.t_min)) {
      vector const p = ctx.ray_origin + ctx.ray_dir * t;
      // "Si la distancia entre el punto de intersección I y el punto del plano P es mayor que el
      // radio r se considera que no hay intersección"
      if ((p - plane.point).squared_magnitude() <= ctx.radius * ctx.radius) {
        ctx.hit_point = p;
        ctx.t_hit     = t;
        return true;
      }
    }

    return false;
  }

  // funcion para procesar bases (menos de 4 parámetros y <40 líneas)
  bool process_bases(CylinderRayContext & ctx, std::array<BasePlane, 2> const & planes,
                     ray_hit & hit, Ray const & r) {
    bool hit_found = false;

    for (auto const & plane : planes) {
      if (intersect_base(ctx, plane)) {
        hit_found = true;
        ctx.t_max = ctx.t_hit;
        hit.t     = ctx.t_hit;
        hit.point = ctx.hit_point;
        hit.set_face_normal(r, plane.normal);
        hit.material = hit.material;
      }
    }

    return hit_found;
  }

}  // namespace

// se da instance-method Cylinder::intersect provided by "../include/cylinder.hpp" → bool
// Parameters: const Ray & r double t_min double t_max ray_hit & hit
bool Cylinder::intersect(Ray const & r, double t_min, double t_max, ray_hit & hit) const {
  // funcion para la intersección con cilindro
  bool hit_found = false;  // Empezamos asumiendo que no se da
  double closest_so_far =
      t_max;  // t es distancia, en este caso máxima porque compararemos con más cercanas
  CylinderRayContext ctx;
  ctx.ray_origin = r.getOrigin();
  ctx.ray_dir    = r.getDirection();
  ctx.cyl_center = center;
  ctx.axis_unit  = axis.normalized();
  ctx.radius     = radius;
  ctx.t_min      = t_min;
  ctx.t_max      = closest_so_far;

  if (intersect_infinite_cylinder(ctx))
  {  // Vamos a calcular la intersección con un cilindro infinito
    double const projection = (ctx.hit_point - center).dot(ctx.axis_unit);
    if (std::abs(projection) <= height / 2.0) {  // Estamos dentro DEL CILINDRO FINITO?
      hit_found      = true;
      closest_so_far = ctx.t_hit;
      ctx.t_max      = ctx.t_hit;
      hit.t          = ctx.t_hit;
      hit.point      = ctx.hit_point;
      vector const outward_normal =
          (hit.point - center - ctx.axis_unit * projection)
              .normalized();  // El vector normal al cilindro en el punto de intersección
      hit.set_face_normal(r, outward_normal);
      hit.material = material;
    }
  }

  std::array<BasePlane, 2> const planes = {
    {{sup_point, ctx.axis_unit}, {inf_point, -ctx.axis_unit}}
  };

  if (process_bases(ctx, planes, hit, r)) {
    hit_found = true;
  }

  return hit_found;
}
