#include "../include/point_of_view.hpp"
#include <cmath>
#include <numbers>

// #include <iostream> //debugging ultimo nuevo añadido

void PointOfView::calc_projection_window() {
  vector const focal      = position - target;  // (v_f)
  double const focal_dist = focal.magnitude();  // (d_f)
  vector const focal_norm = focal.normalized();

  // Altura y anchura de la ventana de proyección
  double const fov_rads = fov * (std::numbers::pi / 180);
  height_p              = 2.0 * std::tan(fov_rads / 2.0) * focal_dist;
  width_p               = height_p * (static_cast<double>(aspect.first) / aspect.second);

  // Vectores directores de la ventana
  vector const u = (north.cross(focal_norm)).normalized();
  vector const v = focal_norm.cross(u);
  horizontal     = width_p * u;
  vertical       = height_p * -v;

  // Vectores de desplazamiento y origen de la ventana de proyección
  vector const delta_x = horizontal / static_cast<double>(width);
  vector const delta_y = vertical / static_cast<double>(height);
  origin = position - focal - 0.5 * (horizontal + vertical) + 0.5 * (delta_x + delta_y);
}

int PointOfView::getHeight() const { return height;} 
double PointOfView::getWidth_p() const { return width_p; }
double PointOfView::getHeight_p() const { return height_p; }
vector PointOfView::getHorizontal() const { return horizontal; }
vector PointOfView::getVertical() const { return vertical; }
vector PointOfView::getOrigin() const { return origin; }
