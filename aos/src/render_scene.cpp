#include "render_scene.hpp"
#include "config.hpp"
#include "create_ppm.hpp"
#include "point_of_view.hpp"
#include "ppm.hpp"
#include "scene.hpp"
#include "structs.hpp"
#include <iostream>
#include <string>
#include <string_view>

namespace rendering {

  void render_scene(render::Config const & config, Scene const & scene,
                    std::string_view output_filename) {
    PointOfView::Params const pov_params{.cfg      = config,
                                         .position = config.camera_position,
                                         .target   = config.camera_target,
                                         .north    = config.camera_north,
                                         .fov      = config.field_of_view,
                                         .aspect   = config.aspect_ratio,
                                         .width    = config.image_width};
    PointOfView const pov(pov_params);
    RenderContext const ctx{&pov, &config, &scene};

    std::cout << "Rendering a " << pov.width << "x" << pov.getHeight() << " image (AOS)...\n";

    // Como ya estamos dentro del namespace 'rendering', llamamos a la función directamente.
    ImagePPM const image = create_image(ctx);

    std::cout << "Saving image to " << output_filename << "...\n";
    save_ppm(std::string(output_filename), image);
    std::cout << "Image saved successfully.\n";
  }

}  // namespace rendering
