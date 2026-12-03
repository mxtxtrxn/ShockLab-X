add_executable(shocklab_tests
  test_main.cpp
  test_euler.cpp
)

target_link_libraries(shocklab_tests PRIVATE shocklab_core)
target_include_directories(shocklab_tests PRIVATE ${CMAKE_SOURCE_DIR}/external/doctest)

add_test(NAME shocklab_tests COMMAND shocklab_tests)
