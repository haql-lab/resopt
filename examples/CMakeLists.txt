add_executable(minimal_example minimal_example.cpp)
target_link_libraries(minimal_example PRIVATE resopt_core)

if(RESOPT_HAQL_FOUND)
  add_executable(optimize_well_placement optimize_well_placement.cpp)
  target_link_libraries(optimize_well_placement PRIVATE resopt_core)
  target_include_directories(optimize_well_placement PRIVATE "${HAQL_DIR}/include")

  add_executable(optimize_rate_allocation optimize_rate_allocation.cpp)
  target_link_libraries(optimize_rate_allocation PRIVATE resopt_core)
  target_include_directories(optimize_rate_allocation PRIVATE "${HAQL_DIR}/include")
endif()
