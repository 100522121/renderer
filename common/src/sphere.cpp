#include "sphere.hpp"
#include "material.hpp"
#include "object.hpp"
#include "ray.hpp"
#include "ray_hit.hpp"
#include <cmath>  // Necesario para std::sqrt
#include <memory>

// Constructor (ya existe)
Sphere::Sphere(vector const & c, double r, std::shared_ptr<Material> const & m)
    : Object(c, r, m) { }

// Destructor (ya existe)
Sphere::~Sphere() = default;

// Reemplaza la función intersect con esta implementación completa
bool Sphere::intersect(Ray const & r, double t_min, double t_max, ray_hit & hit) const {
  vector const oc         = r.getOrigin() - center;
  auto const a            = r.getDirection().squared_magnitude();
  auto const half_b       = oc.dot(r.getDirection());
  auto const c            = oc.squared_magnitude() - radius * radius;
  auto const discriminant = half_b * half_b - a * c;

  if (discriminant < 0) {
    return false;  // Sin intersección
  }

  auto const sqrtd = std::sqrt(discriminant);

  // Encuentra la raíz más cercana que esté en el rango [t_min, t_max]
  auto root = (-half_b - sqrtd) / a;
  if ((root <= t_min) or (t_max <= root)) {
    root = (-half_b + sqrtd) / a;
    if ((root <= t_min) or (t_max <= root)) {
      return false;  // Ambas raíces están fuera del rango aceptable
    }
  }

  // Intersección válida encontrada, rellenamos el registro de hit
  hit.t                       = root;
  hit.point                   = r.getOrigin() + hit.t * r.getDirection();
  vector const outward_normal = (hit.point - center) / radius;
  hit.set_face_normal(r, outward_normal);
  hit.material = material;

  return true;  // ¡Intersección encontrada!
}
