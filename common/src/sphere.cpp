#include "sphere.hpp"
#include "material.hpp"
#include "object.hpp"
#include "vector.hpp"
#include <memory>

Sphere::Sphere(render::vector const & cc, double cr, std::shared_ptr<Material> const & cm)
    : Object(cc, cr, cm) { }  // Usamos Object xq material, centro y radio son atributos de herencia
