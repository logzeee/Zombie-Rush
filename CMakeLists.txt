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
pkg_check_modules(ALLEGRO5_IMAGE REQUIRED IMPORTED_TARGET allegro_image-5)
pkg_check_modules(ALLEGRO5_TTF REQUIRED IMPORTED_TARGET allegro_ttf-5)
pkg_check_modules(ALLEGRO5_AUDIO REQUIRED IMPORTED_TARGET allegro_audio-5)
pkg_check_modules(ALLEGRO5_ACODEC REQUIRED IMPORTED_TARGET allegro_acodec-5)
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
    PkgConfig::ALLEGRO5_IMAGE
    PkgConfig::ALLEGRO5_TTF
    PkgConfig::ALLEGRO5_AUDIO
    PkgConfig::ALLEGRO5_ACODEC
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

# Keep assets beside the executable so launching from another working directory works.
add_custom_command(TARGET zombie_rush POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:zombie_rush>/assets"
)

include(CTest)
if(BUILD_TESTING)
    add_executable(gameplay_rules_test tests/gameplay_rules.cpp
        src/player/Player.cpp src/zombies/Zombie.cpp)
    target_include_directories(gameplay_rules_test PRIVATE include src)
    target_link_libraries(gameplay_rules_test PRIVATE PkgConfig::ALLEGRO5 PkgConfig::ALLEGRO5_PRIMITIVES)
    if(APPLE)
        target_link_libraries(gameplay_rules_test PRIVATE PkgConfig::ALLEGRO5_MAIN)
    endif()
    add_test(NAME gameplay_rules COMMAND gameplay_rules_test)
endif()
