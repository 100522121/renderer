#include "scene.hpp"
#include "cylinder.hpp"
#include "parser_exception.hpp"
#include "sphere.hpp"
#include <material.hpp>
#include <memory>
#include <sstream>
#include <string>

// Aquí va la funcsionalidad de scene

namespace {

  void add_matte(std::stringstream & stream_line, std::string const & line, Scene & my_scene) {
    std::string my_name;
    double red = 0, green = 0, blue = 0;
    stream_line >> my_name >> red >> green >> blue;

    if (stream_line.fail()) {
      throw LittleParameters("matte material", line);
    }

    if (my_scene.materials.contains(my_name)) {
      throw RepeatedName(my_name, line);
    }

    my_scene.materials[my_name] = std::make_shared<Matte>(render::vector(red, green, blue));
  }

  void add_metal(std::stringstream & stream_line, std::string const & line, Scene & my_scene) {
    std::string my_name;
    double red = 0, green = 0, blue = 0, diff = 0;
    stream_line >> my_name >> red >> green >> blue >> diff;

    if (stream_line.fail()) {
      throw LittleParameters("metal material", line);
    }

    if (my_scene.materials.contains(my_name)) {
      throw RepeatedName(my_name, line);
    }

    my_scene.materials[my_name] = std::make_shared<Metal>(render::vector(red, green, blue), diff);
  }

  void add_refractive(std::stringstream & stream_line, std::string const & line, Scene & my_scene) {
    std::string my_name;
    double ind_refrac = 0;
    stream_line >> my_name >> ind_refrac;

    if (stream_line.fail()) {
      throw LittleParameters("refractive material", line);
    }

    if (my_scene.materials.contains(my_name)) {
      throw RepeatedName(my_name, line);
    }

    my_scene.materials[my_name] = std::make_shared<Refractive>(ind_refrac);
  }

  void add_sphere(std::stringstream & stream_line, std::string const & line, Scene & my_scene) {
    double x = 0, y = 0, z = 0, r = 0;
    std::string my_material;
    stream_line >> x >> y >> z >> r >> my_material;

    if (stream_line.fail()) {
      throw LittleParameters("sphere", line);
    }

    std::string extra;
    if (stream_line >> extra) {
      throw ExcessiveParameters("sphere", line, extra);
    }

    if (r <= 0) {
      throw InvalidParameters("sphere", line);
    }

    auto my_mat = my_scene.materials.find(my_material);

    if (my_mat == my_scene.materials.end()) {
      throw MissingMaterial(my_material, line);
    }

    my_scene.objects.push_back(
        std::make_unique<Sphere>(render::vector(x, y, z), r, my_mat->second));
  }

  void add_cylinder(std::stringstream & stream_line, std::string const & line, Scene & my_scene) {
    double x = 0, y = 0, z = 0, r = 0, v1 = 0, v2 = 0, v3 = 0;
    std::string my_material;
    stream_line >> x >> y >> z >> r >> v1 >> v2 >> v3 >> my_material;

    if (stream_line.fail()) {
      throw LittleParameters("cylinder", line);
    }

    std::string extra;
    if (stream_line >> extra) {
      throw ExcessiveParameters("cylinder", line, extra);
    }

    if (r <= 0) {
      throw InvalidParameters("cylinder", line);
    }

    auto my_mat = my_scene.materials.find(my_material);

    if (my_mat == my_scene.materials.end()) {
      throw MissingMaterial(my_material, line);
    }

    my_scene.objects.push_back(std::make_unique<Cylinder>(
        render::vector(x, y, z), r, my_mat->second, render::vector(v1, v2, v3)));
  }

  void add_material(std::stringstream & stream_line, std::string const & line,
                    std::string const & material, Scene & my_scene) {
    if (material == "matte:") {
      add_matte(stream_line, line, my_scene);
    } else if (material == "metal:") {
      add_metal(stream_line, line, my_scene);
    } else if (material == "refractive:") {
      add_refractive(stream_line, line, my_scene);
    }
  }

  void add_object(std::stringstream & stream_line, std::string const & line,
                  std::string const & object_type, Scene & my_scene) {
    if (object_type == "sphere:") {
      add_sphere(stream_line, line, my_scene);
    } else if (object_type == "cylinder:") {
      add_cylinder(stream_line, line, my_scene);
    }
  }

}  // namespace

void Scene::add_material(std::stringstream & stream_line, std::string const & line,
                         std::string const & material) {
  ::add_material(stream_line, line, material, *this);
}

void Scene::add_object(std::stringstream & stream_line, std::string const & line,
                       std::string const & object_type) {
  ::add_object(stream_line, line, object_type, *this);
}
