#include "../include/ray.hpp"
#include "../include/vector.hpp"
#include <cmath>

using render::vector;

Ray::Ray(const vector &o, const vector &dir) :
    origin{o}, direction{dir} {}

render::vector Ray::getOrigin() {
    return origin;
}
render::vector Ray::getDirection() {
    return direction;
}