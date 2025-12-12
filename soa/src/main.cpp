// INCLUDES NECESARIOS
#include "config.hpp"  // Para render::Config
#include "config_parser.hpp"
#include "rendering.hpp"
#include "scene.hpp"  // Para Scene
#include "scene_parser.hpp"
#include <cmath>
#include <exception>  // Para std::exception
#include <iostream>
#include <string>
#include <string_view>
#include <tbb/global_control.h>
#include <vector>

int main(int argc, char * argv[]) {
  tbb::global_control const global_limit(tbb::global_control::max_allowed_parallelism, 128);
  try {
    if (argc != 4) {
      std::cerr << "Error: Invalid number of arguments.\n"
                << "Usage: ./render-soa <config_file> <scene_file> <output_file>\n";
      return 1;
    }

    std::vector<std::string_view> const args(argv + 1, argv + argc);
    std::string_view const config_filename = args[0];
    std::string_view const scene_filename  = args[1];
    std::string_view const output_filename = args[2];

    render::Config const config =
        render::ConfigParser::parse_from_file(std::string(config_filename));
    Scene const scene = SceneParser::parse_file(std::string(scene_filename));

    rendering::render_scene(config, scene, output_filename);

  } catch (std::exception const & e) {
    std::cerr << "Exception caught: " << e.what() << '\n';
    return 1;
  } catch (...) {
    std::cerr << "Unknown exception caught.\n";
    return 1;
  }
  return 0;
}
