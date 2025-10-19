#include "sphere.hpp"

#include "material.hpp"
#include "object.hpp"
#include "ray.hpp"
#include "ray_hit.hpp"
#include <memory>

// Constructor
Sphere::Sphere(vector const & c, double r, std::shared_ptr<Material> const & m)
    : Object(c, r, m) { }

// Destructor definido aquí para generar la vtable
Sphere::~Sphere() = default;

// Método intersect: variables “silenciadas” para no dar warnings
bool Sphere::intersect(Ray const & r, double t_min, double t_max, ray_hit & hit) const {
  (void) r;
  (void) t_min;
  (void) t_max;
  (void) hit;
  return false;
}
