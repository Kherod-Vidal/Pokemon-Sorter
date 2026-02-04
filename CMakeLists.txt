cmake_minimum_required(VERSION 3.16)

# Project name and language
project(PokemonSorter LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Automatically find all .cpp files in src/
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Add executable using all found source files
add_executable(PokemonSorter ${SOURCES})

# Include headers (after target is created)
target_include_directories(PokemonSorter PRIVATE include)

# (Optional) Link external libraries
# target_link_libraries(PokemonSorter PRIVATE someLibrary)
