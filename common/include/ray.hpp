#ifndef RAY_HPP
#define RAY_HPP

#include "vector.hpp"

class Ray {
private:
  render::vector origin;
  render::vector direction;

public:
  Ray(render::vector const & o, render::vector const & dir);
  [[nodiscard]] render::vector getOrigin() const;
  [[nodiscard]] render::vector getDirection() const;
};

#endif
