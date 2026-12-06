cmake_minimum_required(VERSION 3.16)
project(ZombieRush VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Allegro 5 via pkg-config (Homebrew on macOS, distro packages on Linux).
# Windows linking is different; agree on that setup before changing this file.
find_package(PkgConfig REQUIRED)
pkg_check_modules(ALLEGRO5 REQUIRED IMPORTED_TARGET allegro-5)
pkg_check_modules(ALLEGRO5_PRIMITIVES REQUIRED IMPORTED_TARGET allegro_primitives-5)
pkg_check_modules(ALLEGRO5_FONT REQUIRED IMPORTED_TARGET allegro_font-5)
# macOS renames main() and supplies the real entry point in this addon.
if(APPLE)
    pkg_check_modules(ALLEGRO5_MAIN REQUIRED IMPORTED_TARGET allegro_main-5)
endif()

add_executable(zombie_rush
    src/main.cpp
    src/game/Game.cpp
    src/player/Player.cpp
    src/player/Bullet.cpp
    src/zombies/Zombie.cpp
    src/progression/WaveManager.cpp
    src/progression/Score.cpp
)

target_include_directories(zombie_rush PRIVATE include src)
target_link_libraries(zombie_rush PRIVATE
    PkgConfig::ALLEGRO5
    PkgConfig::ALLEGRO5_PRIMITIVES
    PkgConfig::ALLEGRO5_FONT
)
if(APPLE)
    target_link_libraries(zombie_rush PRIVATE PkgConfig::ALLEGRO5_MAIN)
endif()

add_executable(player_test
    tests/player_scene.cpp
    src/player/Player.cpp
    src/player/Bullet.cpp
)

target_include_directories(player_test PRIVATE include src)
target_link_libraries(player_test PRIVATE PkgConfig::ALLEGRO5 PkgConfig::ALLEGRO5_PRIMITIVES)
if(APPLE)
    target_link_libraries(player_test PRIVATE PkgConfig::ALLEGRO5_MAIN)
endif()

add_executable(zombie_test
    tests/zombie_scene.cpp
    src/zombies/Zombie.cpp
    src/progression/WaveManager.cpp
    src/progression/Score.cpp
)

target_include_directories(zombie_test PRIVATE include src)
target_link_libraries(zombie_test PRIVATE
    PkgConfig::ALLEGRO5
    PkgConfig::ALLEGRO5_PRIMITIVES
    PkgConfig::ALLEGRO5_FONT
)
if(APPLE)
    target_link_libraries(zombie_test PRIVATE PkgConfig::ALLEGRO5_MAIN)
endif()
