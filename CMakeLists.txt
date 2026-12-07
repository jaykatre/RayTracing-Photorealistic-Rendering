cmake_minimum_required(VERSION 3.16)
project(RayTracingPhotorealisticRendering LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to an optimized build: a debug build renders many times slower.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(Threads REQUIRED)

add_executable(try_ray try_ray.cpp)
target_link_libraries(try_ray PRIVATE Threads::Threads)

if(MSVC)
  target_compile_options(try_ray PRIVATE /W4 /EHsc)
else()
  target_compile_options(try_ray PRIVATE -Wall -Wextra)
endif()
