#ifndef RAY_HPP
#define RAY_HPP

#include "vector.hpp" 

class Ray {
private:
    render::vector origin;     
    render::vector direction;  
public:
    Ray(const render::vector &o, const render::vector &dir);
    render::vector getOrigin();
    render::vector getDirection();
};

#endif