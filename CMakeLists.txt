cmake_minimum_required(VERSION 3.20)
project(resopt VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(NOT HAQL_DIR)
  set(HAQL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../haql" CACHE PATH "Path to haql project root")
endif()

add_compile_options(
  -Wall -Wextra -Wpedantic -Werror
  -Wshadow -Wnon-virtual-dtor -Wold-style-cast -Wcast-align
  -Wunused -Woverloaded-virtual -Wconversion -Wsign-conversion
  -Wnull-dereference -Wdouble-promotion -Wformat=2
  -D_FORTIFY_SOURCE=3
  -fstack-protector-strong
  -fstack-clash-protection
  -fcf-protection=full
  -fno-common
  -fvisibility=hidden
)

add_link_options(
  -Wl,-z,relro,-z,now
  -Wl,-z,noexecstack
  -Wl,--as-needed
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug" OR CMAKE_BUILD_TYPE STREQUAL "Sanitize")
  add_compile_options(
    -fsanitize=address,undefined
    -fno-omit-frame-pointer
    -fno-sanitize-recover=all
  )
  add_link_options(
    -fsanitize=address,undefined
  )
endif()

set(RESOPT_SOURCES
  src/core/types.cpp
  src/core/problem.cpp
  src/core/constraint.cpp
  src/objective/npv.cpp
  src/objective/recovery.cpp
  src/optimizer/pso.cpp
  src/optimizer/ga.cpp
  src/optimizer/gradient.cpp
)

set(RESOPT_HEADERS
  ${CMAKE_SOURCE_DIR}/include/resopt/resopt.h
  ${CMAKE_SOURCE_DIR}/include/resopt/core/types.h
  ${CMAKE_SOURCE_DIR}/include/resopt/core/problem.h
  ${CMAKE_SOURCE_DIR}/include/resopt/core/constraint.h
  ${CMAKE_SOURCE_DIR}/include/resopt/objective/npv.h
  ${CMAKE_SOURCE_DIR}/include/resopt/objective/recovery.h
  ${CMAKE_SOURCE_DIR}/include/resopt/optimizer/pso.h
  ${CMAKE_SOURCE_DIR}/include/resopt/optimizer/ga.h
  ${CMAKE_SOURCE_DIR}/include/resopt/optimizer/gradient.h
)

add_library(resopt_core STATIC ${RESOPT_SOURCES} ${RESOPT_HEADERS})
target_include_directories(resopt_core PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_compile_features(resopt_core PUBLIC cxx_std_20)
target_link_libraries(resopt_core PUBLIC m)

# Find haql
if(EXISTS "${HAQL_DIR}/build/src/libhaql_core.a")
  message(STATUS "Found haql_core at ${HAQL_DIR}/build/src/libhaql_core.a")
  add_library(haql_core STATIC IMPORTED GLOBAL)
  set_target_properties(haql_core PROPERTIES
    IMPORTED_LOCATION "${HAQL_DIR}/build/src/libhaql_core.a"
    INTERFACE_INCLUDE_DIRECTORIES "${HAQL_DIR}/include"
  )
  target_link_libraries(resopt_core PUBLIC haql_core)
else()
  message(WARNING "haql_core not found at ${HAQL_DIR}/build/src/libhaql_core.a — building without haql dependency")
  add_library(haql_core INTERFACE)
endif()

add_subdirectory(examples)

option(BUILD_TESTS "Build unit tests" OFF)
if(BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
