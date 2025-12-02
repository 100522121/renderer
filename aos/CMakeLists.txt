add_executable(render-aos)
target_sources(render-aos 
    PRIVATE 
      src/main.cpp
      src/render_scene.cpp
      src/pixel_color.cpp
      src/create_ppm.cpp
)
target_include_directories(render-aos PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(render-aos PRIVATE Microsoft.GSL::GSL common TBB::tbb)

add_definitions(-DRENDER_AOS_MAIN)
