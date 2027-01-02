cmake_minimum_required(VERSION 4.0)
project(discord_bot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(glaze_ENABLE_REFLECTION26 ON)
find_package(dpp REQUIRED)
find_package(glaze REQUIRED)

add_compile_options(-freflection)
add_subdirectory(src)
