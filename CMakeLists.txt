cmake_minimum_required(VERSION 3.10)

project(dsac LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include_directories(${CMAKE_SOURCE_DIR}/include)

add_executable(dsac
  src/main.cpp
)

#tests
add_executable(my_test
  tests/catch_main.cpp
  tests/test_vector.cpp
)

# warnings
if (MSVC)
  target_compile_options(my_test PRIVATE /W4)
  target_compile_options(dsac    PRIVATE /W4)
else()
  target_compile_options(my_test PRIVATE -Wall -Wextra -Wpedantic)
  target_compile_options(dsac    PRIVATE -Wall -Wextra -Wpedantic)
endif()


enable_testing()
add_test(NAME my_test COMMAND my_test)
