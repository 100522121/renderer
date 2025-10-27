#include "../include/cylinder.hpp"
#include "../include/vector.hpp"
#include "ray.hpp"
#include "ray_hit.hpp"
#include <array>
#include <cmath>

using render::vector;

vector Cylinder::getAxis() const { return axis; }
double Cylinder::getHeight() const { return height; }
vector Cylinder::getSupVector() const { return sup_vector; }
vector Cylinder::getSupPoint() const { return sup_point; }
vector Cylinder::getInfVector() const { return inf_vector; }
vector Cylinder::getInfPoint() const { return inf_point; }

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
    vector hit_point{0.0, 0.0, 0.0};     // punto de intersección encontrado
    // Inicialización de hit_point para evitar error
  };

  // struct para representar cada base
  struct BasePlane {
    vector point;   // posición de la base
    vector normal;  // normal de la base
  };

        /**
        * @brief Intersecta un rayo con un disco plano (una de las bases del cilindro).
        */
    bool intersect_disk_plane(BasePlane const & base, CylinderRayContext const & ctx, 
                                double & t_hit_base, vector & normal_hit_base) {
        
        // 1. Intersección Rayo-Plano
        double const denom = ctx.ray_dir.dot(base.normal);

        // Rayo paralelo al plano (o casi), no hay intersección
        if (std::abs(denom) < 1e-6) {
            return false;
        }

        // t = distancia al plano
        double const t = (base.point - ctx.ray_origin).dot(base.normal) / denom;

        // Comprobar si t está dentro de los límites y es positivo
        if (t >= ctx.t_max or t <= ctx.t_min) {
            return false;
        }

        // 2. Comprobar si el punto de impacto está dentro del radio del disco
        vector const p = ctx.ray_origin + t * ctx.ray_dir;
        vector const v = p - base.point; 
        
        // Comprobar distancia al cuadrado desde el centro de la base
        if (v.squared_magnitude() <= ctx.radius * ctx.radius) {
            t_hit_base = t;
            normal_hit_base = base.normal;
            return true;
        }

        return false;
    }

    /**
    * @brief Intersecta un rayo con el cuerpo lateral del cilindro, aplicando la restricción de altura.
    */
  // funcion para la intersección con cilindro infinito
    bool intersect_finite_cylinder_body(CylinderRayContext & ctx, double half_height, 
                                        double & t_body, vector & normal_body) {    // vector de origen a centro del cilindro
    vector const oc             = ctx.ray_origin - ctx.cyl_center;
    vector const axis_u = ctx.axis_unit;
        
    // Componentes para la ecuación cuadrática A*t^2 + B*t + C = 0
    vector const cross_dir_axis = ctx.ray_dir.cross(axis_u);  // perpendicular rayo-eje
    vector const cross_oc_axis  = oc.cross(axis_u);           // perpendicular oc-eje

    double const a            = cross_dir_axis.squared_magnitude();
    // Si 'a' es casi cero, el rayo es paralelo al eje (caso especial manejado por las bases)
    if (a < 1e-6) { 
        return false;
    } 

    double const b            = 2.0 * cross_dir_axis.dot(cross_oc_axis);
    double const c            = cross_oc_axis.squared_magnitude() - ctx.radius * ctx.radius;
    double const discriminant = b * b - 4 * a * c;

    // Hay que mirar si tenemos la intersección en el limite del objeto cilindro
    if (discriminant < 0) {
      return false;
    }

    double const sqrt_disc = std::sqrt(discriminant);
    const std::array<double, 2> roots = {
        (-b - sqrt_disc) / (2.0 * a), // t_0 (solución más cercana)
        (-b + sqrt_disc) / (2.0 * a)  // t_1 (solución más lejana)
    };

    bool hit_found = false;
    
    // Buscar la raíz válida más cercana
    for (const double t : roots) {
        if (t > ctx.t_min and t < ctx.t_max) {
            
            // Punto de intersección en el cilindro infinito
            vector const p = ctx.ray_origin + t * ctx.ray_dir;

            // Proyección sobre el eje (verificamos si el punto cae dentro de la altura)
            vector const v_from_center = p - ctx.cyl_center;
            double const proj_dist = v_from_center.dot(axis_u);

            // Restricción de altura: -h/2 <= proj_dist <= h/2
            if (proj_dist >= -half_height and proj_dist <= half_height) {
                
                if (!hit_found or t < t_body) {
                    t_body = t;
                    // Calcular la normal: N = (P - C_p) / R
                    vector const center_proj = ctx.cyl_center + proj_dist * axis_u;
                    normal_body = (p - center_proj).normalized();
                    hit_found = true;
                    ctx.t_max = t; // Importante: actualiza t_max para la siguiente raíz/base
                }
            }
        }
    }
    return hit_found;
    }
} // namespace anónimo

// se da instance-method Cylinder::intersect provided by "../include/cylinder.hpp" → bool
// Parameters: const Ray & r double t_min double t_max ray_hit & hit
// Implementación de Cylinder::intersect
bool Cylinder::intersect(Ray const & r, double t_min, double t_max, ray_hit & hit) const {
// CORRECCIÓN 1: 'override' solo se usa en el .hpp, se elimina aquí
    
    // Preparar el contexto
    vector const axis_unit = axis.normalized();
    double const half_height = height * 0.5;

    CylinderRayContext ctx{
        .ray_origin = r.getOrigin(),
        .ray_dir    = r.getDirection(),
        .cyl_center = center,
        .axis_unit  = axis_unit,
        .radius     = radius,
        .t_min      = t_min,
        .t_max      = t_max,
    };

    double closest_t = t_max;
    vector hit_normal;
    bool found_hit = false;

    // --- 1. Intersección con el CUERPO LATERAL ---
    double t_body = t_max; 
    vector normal_body;
    
    if (intersect_finite_cylinder_body(ctx, half_height, t_body, normal_body)) {
        closest_t = t_body;
        hit_normal = normal_body;
        found_hit = true;
        // ctx.t_max ya está actualizado dentro de intersect_finite_cylinder_body
    }
    
    // --- 2. Intersección con las BASES ---
    // Actualizar t_max para que solo encontremos bases más cercanas que el cuerpo
    ctx.t_max = closest_t; 
    
    // Base Superior (Normal: +axis)
    BasePlane const sup_base{sup_point, axis_unit};
    double t_sup = 0;
    vector normal_sup;
    
    if (intersect_disk_plane(sup_base, ctx, t_sup, normal_sup)) {
        closest_t = t_sup;
        hit_normal = normal_sup;
        found_hit = true;
        ctx.t_max = closest_t; // Actualizar t_max para la base inferior
    }

    // Base Inferior (Normal: -axis)
    BasePlane const inf_base{inf_point, -axis_unit};
    double t_inf = 0;
    vector normal_inf;
    
    // ctx.t_max ya está actualizado
    if (intersect_disk_plane(inf_base, ctx, t_inf, normal_inf)) {
        // En este punto, t_inf debe ser < closest_t (que es ctx.t_max)
        closest_t = t_inf;
        hit_normal = normal_inf;
        found_hit = true;
    }
    
    // --- 3. Resultado Final ---

    if (found_hit) {
        // Llenar la estructura ray_hit con el resultado más cercano
        hit.t = closest_t;
        hit.point = r.getOrigin() + closest_t * r.getDirection();
        hit.material = material;
        
        // Llama a set_face_normal para que la normal apunte correctamente
        hit.set_face_normal(r, hit_normal); 
        return true;
    }

    return false;
}