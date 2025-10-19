#include "../include/ray.hpp"
#include "../include/vector.hpp"
#include <cmath>

using render::vector;

Ray::Ray(vector const & o, vector const & dir) : origin{o}, direction{dir} { }

render::vector Ray::getOrigin() const {
<<<<<<< HEAD
    return origin;
}
render::vector Ray::getDirection() const {
    return direction;
}
=======
  return origin;
}

render::vector Ray::getDirection() const {
  return direction;
}
>>>>>>> b887619 (colison rayo-cilindro + tests)
