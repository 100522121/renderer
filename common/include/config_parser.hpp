#ifndef CONFIG_PARSER_HPP_
#define CONFIG_PARSER_HPP_

#include "config.hpp"
#include <iosfwd>
#include <string>

namespace render {

  class ConfigParser {
  public:
    static Config parse(std::istream & input);
    static Config parse_from_file(std::string const & filename);

  private:
    // ¡CORRECCIÓN CRÍTICA! Añadir 'static' a todas las funciones auxiliares.
    static void parse_aspect_ratio(std::stringstream & stream, Config & config,
                                   std::string const & line);
    static void parse_image_width(std::stringstream & stream, Config & config,
                                  std::string const & line);
    static void parse_field_of_view(std::stringstream & stream, Config & config,
                                    std::string const & line);
    static void parse_samples_per_pixel(std::stringstream & stream, Config & config,
                                        std::string const & line);
    static void parse_max_depth(std::stringstream & stream, Config & config,
                                std::string const & line);
    static void parse_rng_seed(std::stringstream & stream, uint64_t & seed,
                               std::string const & line, std::string const & key);
    static void parse_background_color(std::stringstream & stream, render::vector & color,
                                       std::string const & line, std::string const & key);
    static void parse_gamma(std::stringstream & stream, Config & config);
    static void parse_camera_position(std::stringstream & stream, Config & config);
    static void parse_camera_target(std::stringstream & stream, Config & config);
    static void parse_camera_north(std::stringstream & stream, Config & config);
    static void parse_config_line(std::string const & key, std::stringstream & line_stream,
                                  Config & config, std::string const & line);
    static void validate_no_extra_data(std::stringstream & line_stream, std::string const & key,
                                       std::string const & line);
  };

}  // namespace render
#endif
