#include "cylinder.hpp"
#include "material.hpp"
#include "object.hpp"
#include "vector.hpp"
#include <memory>

// Implementación del constructor de Cylinder. Alterado para ajustarse a los tests
Cylinder::Cylinder(render::vector const & cc, double cr, render::vector const & ca,
                   std::shared_ptr<Material> const & cm)
    : Object(cc, cr, cm), axis(ca) { }
