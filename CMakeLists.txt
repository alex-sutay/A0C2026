cmake_minimum_required(VERSION 3.11.0)
project(AoC2026 VERSION 0.1.0 LANGUAGES C)

file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS src/*.c include/*.h)

add_executable(AoC2026 ${SOURCE_FILES})

target_include_directories(AoC2026 PRIVATE include)
