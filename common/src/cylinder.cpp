#include "../include/cylinder.hpp"
#include "../include/vector.hpp"
#include "ray.hpp"
#include "ray_hit.hpp"
#include <array>
#include <cmath>
#include <memory>  // Se añade por si Material es un shared_ptr

using render::vector;

// --- Getters (sin cambios) ---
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

// --- Funciones auxiliares en un espacio de nombres anónimo ---
namespace {

  struct CylinderRayContext {
    vector ray_origin;    // Origen del rayo.
    vector ray_dir;       // Dirección del rayo.
    vector cyl_center;    // Centro del cilindro.
    vector axis_unit;     // Eje del cilindro (normalizado).
    double radius = 0.0;  // Radio del cilindro.
    double t_min  = 0.0;  // t mínimo permitido.
    double t_max  = 0.0;  // t máximo (distancia más cercana hasta ahora).
  };

  struct BasePlane {
    vector point;   // Punto en el plano de la base.
    vector normal;  // Normal del plano de la base.
  };

  struct IntersectionResult {
    double t = 0.0;             // Parámetro t de la intersección.
    vector normal;              // Normal en el punto de intersección.
    bool has_hit      = false;  // Indica si se encontró una intersección.
    bool updated_tmax = false;  // Indica si t_max en el contexto fue actualizado.
  };

  // --- Funciones auxiliares de bajo nivel (sin cambios significativos) ---

  bool intersect_disk_plane(BasePlane const & base, CylinderRayContext const & ctx,
                            double & t_hit_base, vector & normal_hit_base) {
    double const denom = ctx.ray_dir.dot(base.normal);
    if (std::abs(denom) < 1e-6) {
      return false;
    }  // Rayo paralelo al plano.

    double const t = (base.point - ctx.ray_origin).dot(base.normal) / denom;
    if (t >= ctx.t_max or t <= ctx.t_min) {
      return false;
    }  // Fuera de los límites.

    vector const p = ctx.ray_origin + t * ctx.ray_dir;
    if ((p - base.point).squared_magnitude() <= ctx.radius * ctx.radius) {
      t_hit_base      = t;
      normal_hit_base = base.normal;
      return true;
    }
    return false;
  }

  bool intersect_finite_cylinder_body(CylinderRayContext & ctx, double half_height, double & t_body,
                                      vector & normal_body) {
    vector const oc             = ctx.ray_origin - ctx.cyl_center;
    vector const cross_dir_axis = ctx.ray_dir.cross(ctx.axis_unit);
    vector const cross_oc_axis  = oc.cross(ctx.axis_unit);
    double const a              = cross_dir_axis.squared_magnitude();
    if (a < 1e-6) {
      return false;
    }  // Rayo paralelo al eje.

    double const b            = 2.0 * cross_dir_axis.dot(cross_oc_axis);
    double const c            = cross_oc_axis.squared_magnitude() - ctx.radius * ctx.radius;
    double const discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) {
      return false;
    }  // No hay raíces reales.

    double const sqrt_disc            = std::sqrt(discriminant);
    std::array<double, 2> const roots = {(-b - sqrt_disc) / (2.0 * a),
                                         (-b + sqrt_disc) / (2.0 * a)};

    for (double const t : roots) {
      if (t <= ctx.t_min or t >= ctx.t_max) {
        continue;
      }  // Buscar la raíz válida más cercana.

      vector const p             = ctx.ray_origin + t * ctx.ray_dir;
      vector const v_from_center = p - ctx.cyl_center;
      double const proj_dist     = v_from_center.dot(ctx.axis_unit);

      if (std::abs(proj_dist) <= half_height) {  // ¿Está dentro de la altura del cilindro?
        t_body                   = t;
        vector const center_proj = ctx.cyl_center + proj_dist * ctx.axis_unit;
        // ---- CORRECCIÓN IMPORTANTE: no normalizamos aquí ----
        // Antes se hacía: normal_body = (p - center_proj).normalized();
        // Quitar la normalización evita artefactos en el sombreado lateral.
        normal_body              = (p - center_proj);
        ctx.t_max                = t;  // Actualiza t_max para futuras pruebas.
        return true;                   // Se encontró la primera intersección válida más cercana.
      }
    }
    return false;
  }

  // --- Nuevas funciones auxiliares de alto nivel ---

  /**
   * @brief Comprueba la intersección con el cuerpo lateral del cilindro.
   */
  void check_body(CylinderRayContext & ctx, double half_height, IntersectionResult & result) {
    double t_body      = 0.0;
    vector normal_body = {};
    if (intersect_finite_cylinder_body(ctx, half_height, t_body, normal_body)) {
      result.has_hit = true;
      result.t       = t_body;
      result.normal  = normal_body;
    }
  }

  /**
   * @brief Comprueba la intersección con ambas bases (superior e inferior).
   */
  void check_all_bases(Cylinder const & cyl, CylinderRayContext & ctx,
                       IntersectionResult & result) {
    // Base Superior (Normal: +axis)
    BasePlane const sup_base{cyl.getSupPoint(), ctx.axis_unit};
    double t_sup      = 0.0;
    vector normal_sup = {};
    if (intersect_disk_plane(sup_base, ctx, t_sup, normal_sup)) {
      result.has_hit = true;
      result.t       = t_sup;
      result.normal  = normal_sup;
      ctx.t_max      = t_sup;  // Actualizar t_max para la prueba de la base inferior.
    }

    // Base Inferior (Normal: -axis)
    BasePlane const inf_base{cyl.getInfPoint(), -ctx.axis_unit};
    double t_inf      = 0.0;
    vector normal_inf = {};
    if (intersect_disk_plane(inf_base, ctx, t_inf, normal_inf)) {
      result.has_hit = true;
      result.t       = t_inf;
      result.normal  = normal_inf;
      // No es necesario actualizar ctx.t_max aquí, es la última prueba.
    }
  }

  /**
   * @brief Rellena la estructura ray_hit si se encontró una intersección válida.
   */
  void finalize_hit(ray_hit & hit, Ray const & r, IntersectionResult const & result,
                    Cylinder const & cyl) {
    hit.t        = result.t;
    hit.point    = r.getOrigin() + result.t * r.getDirection();
    hit.material = cyl.getMaterial();
    // set_face_normal usará 'result.normal' tal cual; si necesitas que la normal
    // sea unitaria en otros sitios, normalízala más abajo donde corresponda.
    hit.set_face_normal(r, result.normal);  // Asegura que la normal apunte hacia afuera.
  }

}  // namespace

// --- Implementación principal de Cylinder::intersect ---

bool Cylinder::intersect(Ray const & r, double t_min, double t_max, ray_hit & hit) const {
  CylinderRayContext ctx{
    // --- 1. Preparar el contexto ---
    .ray_origin = r.getOrigin(),
    .ray_dir    = r.getDirection(),
    .cyl_center = center,
    .axis_unit  = axis.normalized(),
    .radius     = radius,
    .t_min      = t_min,
    .t_max      = t_max,
  };

  IntersectionResult closest_hit;
  closest_hit.t = t_max;

  // --- 2. Intersección con el CUERPO LATERAL ---
  check_body(ctx, height * 0.5, closest_hit);

  // --- 3. Intersección con las BASES ---
  // ctx.t_max ya fue actualizado por check_body si hubo un hit.
  check_all_bases(*this, ctx, closest_hit);

  // --- 4. Resultado Final ---
  if (closest_hit.has_hit) {
    finalize_hit(hit, r, closest_hit, *this);
    return true;
  }

  return false;
}
