#ifndef POV_HPP_
#define POV_HPP_
#include "../include/config.hpp"
#include "../include/vector.hpp"
#include <cstdint>

using render::vector;

class PointOfView {
private:
  // Ventana de proyección
  double width_p{0.0};   // (w_p)
  double height_p{0.0};  // (h_p)
  vector horizontal;     // (p_h)
  vector vertical;       // (p_v)
  vector origin;         // (O)

  void calc_projection_window();

public:
  vector position;
  vector target;
  vector north;
  double fov;
  std::pair<int, int> aspect;
  int width;
  int height;
  uint64_t seed;

  struct Params {
    render::Config cfg;  // NOTA TEMPORAL: primero, creo un objeto de config porque no es static

    // Geometría del punto de vista
    vector position{cfg.camera_position};
    vector target{cfg.camera_target};
    vector north{cfg.camera_north};
    double fov{cfg.field_of_view};
    std::pair<int, int> aspect{cfg.aspect_ratio};
    int width{cfg.image_width};

    // Semilla para el generador de números aleatorios
    uint64_t seed = cfg.material_rng_seed;
  };

  PointOfView(Params const & param)
      : position{param.position},
        target{param.target},
        north{param.north},
        fov{param.fov},
        aspect{param.aspect},
        width{param.width},
        height(static_cast<int>((static_cast<double>(param.width) * param.aspect.second / param.aspect.first))),
        seed{param.seed}
  {
    calc_projection_window();
  }

  [[nodiscard]] int getHeight() const;
  [[nodiscard]] double getWidth_p() const;
  [[nodiscard]] double getHeight_p() const;
  [[nodiscard]] vector getHorizontal() const;
  [[nodiscard]] vector getVertical() const;
  [[nodiscard]] vector getOrigin() const;
};
#endif