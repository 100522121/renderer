#include "vector.hpp"
#include <exception>
#include <iostream>

// try-catch añadido para evitar excepciones del main
int main() {
  try {
    std::cout << "Starting AOS rendering\n";
    render::vector const vec{1.0, 2.0, 3.0};
    std::cout << "Vector magnitude: " << vec.magnitude() << '\n';
  } catch (std::exception const & e) {
    std::cout << "Exception caught: " << e.what() << '\n';
    return 1;
  } catch (...) {
    std::cout << "Unknown exception caught.\n";
    return 1;
  }
  return 0;
}
