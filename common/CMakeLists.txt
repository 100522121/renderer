add_library(common STATIC)

target_sources(common 
    PRIVATE 
        src/scene_parser.cpp
        src/scene.cpp
        src/material.cpp
        src/object.cpp
        src/cylinder.cpp
        src/ray.cpp
        src/config_parser.cpp
        src/point_of_view.cpp
        src/sphere.cpp
        src/trace.cpp
        src/ppm.cpp
)

target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(common PUBLIC Microsoft.GSL::GSL TBB::tbb)
