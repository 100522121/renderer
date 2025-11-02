set(COMMON_SRC_FILES 
  "${CMAKE_SOURCE_DIR}/soa/src/create_ppm.cpp"
  "${CMAKE_SOURCE_DIR}/soa/src/pixel_color.cpp"
  "${CMAKE_SOURCE_DIR}/soa/src/render_scene.cpp"
)

set(CURRENT_DIR_SRC_FILES 
  "${CMAKE_CURRENT_SOURCE_DIR}/test_create_ppm.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/test_pixel_color.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/test_render_scene.cpp"
)

 add_unit_test_target(
   TARGET_NAME utsoa
   SOURCE_FILES ${COMMON_SRC_FILES} ${CURRENT_DIR_SRC_FILES}
   LIBRARY_FILTER soa
   COVERAGE_DIR coverage-soa
   LIBRARY_TO_LINK common
   INCLUDE_DIRS ${CMAKE_SOURCE_DIR}/soa/include
 )
