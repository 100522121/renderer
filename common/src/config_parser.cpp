#include "config_parser.hpp"
#include "config.hpp"
#include "vector.hpp"
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace render {

  // --- Implementaciones de funciones auxiliares estáticas ---

  void ConfigParser::parse_aspect_ratio(std::stringstream & stream, Config & config,
                                        std::string const & line) {
    stream >> config.aspect_ratio.first >> config.aspect_ratio.second;
    if (config.aspect_ratio.first <= 0 or config.aspect_ratio.second <= 0) {
      std::cerr << "Error: Invalid value for key: [aspect_ratio:]\n";
      std::cerr << "Line: \"" << line << "\"\n";
      std::exit(1);
    }
  }

  void ConfigParser::parse_image_width(std::stringstream & stream, Config & config,
                                       std::string const & line) {
    stream >> config.image_width;
    if (config.image_width <= 0) {
      std::cerr << "Error: Invalid value for key: [image_width:]\n";
      std::cerr << "Line: \"" << line << "\"\n";
      std::exit(1);
    }
  }

  void ConfigParser::parse_field_of_view(std::stringstream & stream, Config & config,
                                         std::string const & line) {
    stream >> config.field_of_view;
    if (config.field_of_view <= 0.0 or config.field_of_view >= 180.0) {
      std::cerr << "Error: Invalid value for key: [field_of_view:]\n";
      std::cerr << "Line: \"" << line << "\"\n";
      std::exit(1);
    }
  }

  void ConfigParser::parse_samples_per_pixel(std::stringstream & stream, Config & config,
                                             std::string const & line) {
    stream >> config.samples_per_pixel;
    if (config.samples_per_pixel <= 0) {
      std::cerr << "Error: Invalid value for key: [samples_per_pixel:]\n";
      std::cerr << "Line: \"" << line << "\"\n";
      std::exit(1);
    }
  }

  void ConfigParser::parse_max_depth(std::stringstream & stream, Config & config,
                                     std::string const & line) {
    stream >> config.max_depth;
    if (config.max_depth <= 0) {
      std::cerr << "Error: Invalid value for key: [max_depth:]\n";
      std::cerr << "Line: \"" << line << "\"\n";
      std::exit(1);
    }
  }

  void ConfigParser::parse_rng_seed(std::stringstream & stream, uint64_t & seed,
                                    std::string const & line, std::string const & key) {
    stream >> seed;
    if (seed == 0) {
      std::cerr << "Error: Invalid value for key: [" << key << "]\n";
      std::cerr << "Line: \"" << line << "\"\n";
      std::exit(1);
    }
  }

  void ConfigParser::parse_background_color(std::stringstream & stream, render::vector & color,
                                            std::string const & line, std::string const & key) {
    double temp_x{}, temp_y{}, temp_z{};
    stream >> temp_x >> temp_y >> temp_z;

    if (temp_x < 0.0 or
        temp_x > 1.0 or
        temp_y < 0.0 or
        temp_y > 1.0 or
        temp_z < 0.0 or
        temp_z > 1.0)
    {
      std::cerr << "Error: Invalid value for key: [" << key << "]\n";
      std::cerr << "Line: \"" << line << "\"\n";
      std::exit(1);
    }
    color = render::vector(temp_x, temp_y, temp_z);
  }

  void ConfigParser::parse_gamma(std::stringstream & stream, Config & config) {
    stream >> config.gamma;
  }

  void ConfigParser::parse_camera_position(std::stringstream & stream, Config & config) {
    double x{}, y{}, z{};
    stream >> x >> y >> z;
    config.camera_position = render::vector(x, y, z);
  }

  void ConfigParser::parse_camera_target(std::stringstream & stream, Config & config) {
    double x{}, y{}, z{};
    stream >> x >> y >> z;
    config.camera_target = render::vector(x, y, z);
  }

  void ConfigParser::parse_camera_north(std::stringstream & stream, Config & config) {
    double x{}, y{}, z{};
    stream >> x >> y >> z;
    config.camera_north = render::vector(x, y, z);
  }

  void ConfigParser::parse_config_line(std::string const & key, std::stringstream & line_stream,
                                       Config & config, std::string const & line) {
    if (key == "aspect_ratio:") {
      parse_aspect_ratio(line_stream, config, line);
    } else if (key == "image_width:") {
      parse_image_width(line_stream, config, line);
    } else if (key == "gamma:") {
      parse_gamma(line_stream, config);
    } else if (key == "camera_position:") {
      parse_camera_position(line_stream, config);
    } else if (key == "camera_target:") {
      parse_camera_target(line_stream, config);
    } else if (key == "camera_north:") {
      parse_camera_north(line_stream, config);
    } else if (key == "field_of_view:") {
      parse_field_of_view(line_stream, config, line);
    } else if (key == "samples_per_pixel:") {
      parse_samples_per_pixel(line_stream, config, line);
    } else if (key == "max_depth:") {
      parse_max_depth(line_stream, config, line);
    } else if (key == "material_rng_seed:") {
      parse_rng_seed(line_stream, config.material_rng_seed, line, key);
    } else if (key == "ray_rng_seed:") {
      parse_rng_seed(line_stream, config.ray_rng_seed, line, key);
    } else if (key == "background_dark_color:") {
      parse_background_color(line_stream, config.background_dark_color, line, key);
    } else if (key == "background_light_color:") {
      parse_background_color(line_stream, config.background_light_color, line, key);
    } else {
      std::cerr << "Error: Unknown configuration key: [" << key << "]\n";
      std::exit(1);
    }
  }

  void ConfigParser::validate_no_extra_data(std::stringstream & line_stream,
                                            std::string const & key, std::string const & line) {
    if (line_stream.fail()) {
      std::cerr << "Error: Invalid value for key: [" << key << "]\n";
      std::cerr << "Line: \"" << line << "\"\n";
      std::exit(1);
    }

    std::string extra_data;
    // Consume whitespace, then read the rest of the line.
    std::getline(line_stream >> std::ws, extra_data);
    if (!extra_data.empty()) {
      std::cerr << "Error: Extra data after configuration value for key: [" << key << "]\n";
      std::cerr << "Extra: \"" << extra_data << "\"\n";
      std::cerr << "Line: \"" << line << "\"\n";
      std::exit(1);
    }
  }

  // --- Implementaciones de funciones públicas ---

  Config ConfigParser::parse_from_file(std::string const & filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
      std::cerr << "Error: Could not open configuration file: " << filename << '\n';
      std::exit(1);
    }
    return parse(file);
  }

  Config ConfigParser::parse(std::istream & input) {
    Config config;
    std::string line;

    while (std::getline(input, line)) {
      std::stringstream line_stream(line);
      std::string key;
      line_stream >> key;

      if (key.empty() or key[0] == '#') {
        continue;
      }

      parse_config_line(key, line_stream, config, line);
      validate_no_extra_data(line_stream, key, line);
    }
    return config;
  }

}  // namespace render
