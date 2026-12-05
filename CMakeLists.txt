cmake_minimum_required(VERSION 3.16)
project(ZombieRush VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Allegro 5 via pkg-config (Homebrew on macOS, distro packages on Linux).
# Windows linking is different; agree on that setup before changing this file.
find_package(PkgConfig REQUIRED)
pkg_check_modules(ALLEGRO5 REQUIRED IMPORTED_TARGET allegro-5)

add_executable(zombie_rush
    src/main.cpp
)

target_include_directories(zombie_rush PRIVATE include)
target_link_libraries(zombie_rush PRIVATE PkgConfig::ALLEGRO5)

# Add module sources as they land:
# src/game/, src/player/, src/zombies/, src/progression/
