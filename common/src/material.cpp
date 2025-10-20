#include "../include/material.hpp"
#include "../include/random.hpp"
#include "../include/ray.hpp"
#include "../include/ray_hit.hpp"  // Añadido para tener la definición completa de ray_hit
#include "../include/vector.hpp"
#include <algorithm>  // para std::min
#include <cmath>
#include <stdexcept>

using render::vector;

// =================================================================================
// Implementaciones para la clase Matte
// =================================================================================

vector Matte::getReflectance() const {
  return reflectance;
}

void Matte::setReflectance(vector refl) {
  if ((refl.getX() >= 0 and refl.getX() <= 1) and
      (refl.getY() >= 0 and refl.getY() <= 1) and
      (refl.getZ() >= 0 and refl.getZ() <= 1))
  {
    reflectance = refl;
  } else {
    throw std::invalid_argument("El valor debe estar entre 0 y 1");
  }
}

// --- TU NUEVA IMPLEMENTACIÓN ---
bool Matte::scatter(Ray const & r_in, ray_hit const & rec, vector & attenuation,
                    Ray & scattered) const {
  (void)
      r_in;  // No usamos el rayo de entrada para el material mate, pero debe estar por la interfaz

  // La nueva dirección es la normal de la superficie + un vector aleatorio en una esfera unitaria
  auto scatter_direction = rec.normal + random_in_unit_sphere().normalized();

  // Si el vector aleatorio es opuesto a la normal, el resultado podría ser casi cero.
  // Lo gestionamos para evitar problemas numéricos.
  if (scatter_direction.squared_magnitude() < 1e-8) {
    scatter_direction = rec.normal;
  }

  scattered   = Ray(rec.point, scatter_direction);
  attenuation = reflectance;  // La atenuación (color) es la reflectancia del material
  return true;                // Un material mate siempre dispersa la luz
}

// =================================================================================
// Implementaciones para la clase Metal
// =================================================================================

vector Metal::getReflectance() const {
  return reflectance;
}

double Metal::getDiffusion() const {
  return diffusion;
}

void Metal::setReflectance(vector refl) {
  if ((refl.getX() >= 0 and refl.getX() <= 1) and
      (refl.getY() >= 0 and refl.getY() <= 1) and
      (refl.getZ() >= 0 and refl.getZ() <= 1))
  {
    reflectance = refl;
  } else {
    throw std::invalid_argument("El valor debe estar entre 0 y 1");
  }
}

// --- ADAPTACIÓN DEL CÓDIGO DE JUAN A LA NUEVA INTERFAZ ---
bool Metal::scatter(Ray const & r_in, ray_hit const & rec, vector & attenuation,
                    Ray & scattered) const {
  // La lógica de reflexión especular de Juan se mantiene
  vector const reflected = r_in.getDirection().normalized() -
                           2.0 * r_in.getDirection().normalized().dot(rec.normal) * rec.normal;

  // El nuevo rayo tiene un origen en el punto de impacto y una dirección que es la reflexión +
  // difusión
  scattered = Ray(rec.point, reflected + diffusion * random_in_unit_sphere());

  // La atenuación es la reflectancia del metal
  attenuation = reflectance;

  // Un rayo se dispersa solo si el nuevo vector de dirección apunta hacia afuera de la superficie
  return scattered.getDirection().dot(rec.normal) > 0;
}

// =================================================================================
// Implementaciones para la clase Refractive
// =================================================================================

double Refractive::getRefraction() const {
  return refraction;
}

namespace {  // Funciones auxiliares para la lógica de refracción

  // Usa la aproximación de Schlick para la reflectancia variable con el ángulo
  double reflectance_schlick(double cosine, double ref_idx) {
    auto r0 = (1 - ref_idx) / (1 + ref_idx);
    r0      = r0 * r0;
    return r0 + (1 - r0) * std::pow(1 - cosine, 5);
  }

}  // namespace

bool Refractive::scatter(Ray const & r_in, ray_hit const & rec, vector & attenuation,
                         Ray & scattered) const {
  // Los materiales dieléctricos/refractivos no tienen color, por lo que no atenúan el color.
  attenuation = vector(1.0, 1.0, 1.0);

  // Determina si el rayo entra o sale del objeto para calcular el ratio de refracción
  double const refraction_ratio = rec.front_face ? (1.0 / refraction) : refraction;

  vector const unit_direction = r_in.getDirection().normalized();
  double const cos_theta      = std::min((-unit_direction).dot(rec.normal), 1.0);
  double const sin_theta      = std::sqrt(1.0 - cos_theta * cos_theta);

  // Comprueba si la refracción es posible (ley de Snell)
  // ¡CORRECCIÓN AQUÍ! Se añade 'const'
  bool const cannot_refract = refraction_ratio * sin_theta > 1.0;
  vector direction;

  // Decide si el rayo se refleja (reflexión total interna) o se refracta
  if (cannot_refract or reflectance_schlick(cos_theta, refraction_ratio) > random_double()) {
    // El rayo se refleja
    direction = unit_direction - 2.0 * unit_direction.dot(rec.normal) * rec.normal;
  } else {
    // El rayo se refracta
    vector const r_out_perp = refraction_ratio * (unit_direction + cos_theta * rec.normal);
    vector const r_out_parallel =
        -std::sqrt(std::abs(1.0 - r_out_perp.squared_magnitude())) * rec.normal;
    direction = r_out_perp + r_out_parallel;
  }

  scattered = Ray(rec.point, direction);
  return true;  // El rayo siempre se dispersa (ya sea por reflexión o refracción)
}
