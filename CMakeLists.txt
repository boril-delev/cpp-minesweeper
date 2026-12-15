cmake_minimum_required(VERSION 3.16)

project(minesweeper LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Emit compile_commands.json for editors / clangd.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

add_executable(minesweeper
    src/lib/vector.cpp
    src/lib/error.cpp
    src/game/field.cpp
    src/game/player-field.cpp
    src/game/game.cpp
    src/ui/line-stream.cpp
    src/ui/command.cpp
    src/ui/state.cpp
    src/main.cpp
)

target_include_directories(minesweeper PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(minesweeper PRIVATE /W4)
else()
    target_compile_options(minesweeper PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Put the executable in bin/ (already git-ignored).
set_target_properties(minesweeper PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin
)
