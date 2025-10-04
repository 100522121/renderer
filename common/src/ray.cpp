#include "../include/ray.hpp"
#include <cmath>

Ray::Ray(const render::vector &o, const render::vector &dir) :
    origin{o}, direction{dir} {}

render::vector Ray::getOrigin() {
    return origin;
}
render::vector Ray::getDirection() {
    return direction;
}