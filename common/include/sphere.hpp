#ifndef SPHERE_HPP_
#define SPHERE_HPP_

#include "material.hpp"
#include "object.hpp"
#include "vector.hpp"
#include <memory>

using render::vector;

class Sphere : public Object {
public:
  Sphere(vector const & c, double r, std::shared_ptr<Material> const & m);

  ~Sphere() override;

  Sphere(Sphere const &)             = delete;
  Sphere & operator=(Sphere const &) = delete;
  Sphere(Sphere &&)                  = default;
  Sphere & operator=(Sphere &&)      = default;

  bool intersect(Ray const & r, double t_min, double t_max, ray_hit & hit) const override;
};

#endif  // SPHERE_HPP_
