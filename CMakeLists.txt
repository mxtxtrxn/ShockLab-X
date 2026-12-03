cmake_minimum_required(VERSION 3.16)
project(shocklabx LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Eigen3 3.3 QUIET NO_MODULE)
if(NOT TARGET Eigen3::Eigen)
  add_library(Eigen3::Eigen INTERFACE IMPORTED)
  set_target_properties(Eigen3::Eigen PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/external/eigen"
  )
  message(STATUS "Eigen3 not found on system: using vendored headers in external/eigen")
endif()

add_library(shocklab_core
  src/euler/rusanov.cpp
)
target_include_directories(shocklab_core PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(shocklab_core PUBLIC Eigen3::Eigen)

enable_testing()
add_subdirectory(tests)
add_subdirectory(apps)
