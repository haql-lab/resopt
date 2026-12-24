cmake_minimum_required(VERSION 3.20)
project(resopt VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(GNUInstallDirs)
if(DEFINED SKBUILD_SCRIPTS_DIR)
  set(HAQL_INSTALL_BINDIR "${SKBUILD_SCRIPTS_DIR}")
else()
  set(HAQL_INSTALL_BINDIR "${CMAKE_INSTALL_BINDIR}")
endif()
if(DEFINED SKBUILD_HEADERS_DIR)
  set(HAQL_INSTALL_INCLUDEDIR "${SKBUILD_HEADERS_DIR}")
else()
  set(HAQL_INSTALL_INCLUDEDIR "${CMAKE_INSTALL_INCLUDEDIR}")
endif()
if(DEFINED SKBUILD_PLATLIB_DIR)
  set(HAQL_INSTALL_LIBDIR "${SKBUILD_PLATLIB_DIR}/lib")
else()
  set(HAQL_INSTALL_LIBDIR "${CMAKE_INSTALL_LIBDIR}")
endif()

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

install(TARGETS resopt_core ARCHIVE DESTINATION "${HAQL_INSTALL_LIBDIR}")
install(DIRECTORY include/ DESTINATION "${HAQL_INSTALL_INCLUDEDIR}")

# Find haql (optional — needed only for physics-based examples)
set(RESOPT_HAQL_FOUND FALSE)
if(EXISTS "${HAQL_DIR}/build/src/libhaql_core.a" AND EXISTS "${HAQL_DIR}/include/haql/pinn/reservoir.h")
  message(STATUS "Found haql_core at ${HAQL_DIR}/build/src/libhaql_core.a")
  add_library(haql_core STATIC IMPORTED GLOBAL)
  set_target_properties(haql_core PROPERTIES
    IMPORTED_LOCATION "${HAQL_DIR}/build/src/libhaql_core.a"
    INTERFACE_INCLUDE_DIRECTORIES "${HAQL_DIR}/include"
  )
  target_link_libraries(resopt_core PUBLIC haql_core)
  set(RESOPT_HAQL_FOUND TRUE)
else()
  message(STATUS "haql_core not found at ${HAQL_DIR}/build/src/libhaql_core.a — building resopt without haql integration")
  add_library(haql_core INTERFACE)
endif()

option(BUILD_EXAMPLES "Build example programs" ON)
if(BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()

option(BUILD_TESTS "Build unit tests" OFF)
if(BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/tests/CMakeLists.txt")
  enable_testing()
  add_subdirectory(tests)
endif()
