add_library(common STATIC)

target_sources(common 
    PRIVATE 
        src/vector.cpp
<<<<<<< HEAD
        src/scene_parser.cpp
        src/object.cpp
        src/sphere.cpp
        src/cylinder.cpp
        src/scene.cpp
=======
        src/material.cpp
>>>>>>> 43aadc7 (Correcciones de herencia en los materiales y pruebas unitarias)
)

target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(common PUBLIC Microsoft.GSL::GSL)
