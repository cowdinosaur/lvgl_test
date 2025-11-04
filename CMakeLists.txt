cmake_minimum_required(VERSION 3.16)
project(lvgl_rpi_experiment)

set(CMAKE_C_STANDARD 99)

# Set build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# Check if LVGL exists
if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/lvgl)
    message(FATAL_ERROR "LVGL library not found. Please run:\n"
                       "git clone --recursive https://github.com/lvgl/lvgl.git")
endif()

# LVGL configuration
set(LV_CONF_PATH ${CMAKE_CURRENT_SOURCE_DIR}/lv_conf.h)

# Include LVGL
add_subdirectory(lvgl)

# Create executable
add_executable(lvgl_app
    src/main.c
    src/demo_showcase.c
    src/demo_showcase.h
)

# Include directories
target_include_directories(lvgl_app PRIVATE
    src
    /opt/homebrew/include/SDL2
)

# SDL2 linking
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

# Link libraries
target_link_libraries(lvgl_app
    lvgl::lvgl
    m
    ${SDL2_LIBRARIES}
)

# Add library path for SDL2
target_link_directories(lvgl_app PRIVATE /opt/homebrew/lib)

target_include_directories(lvgl_app PRIVATE ${SDL2_INCLUDE_DIRS})

# Compiler flags
target_compile_options(lvgl_app PRIVATE
    -Wall
    -Wextra
    $<$<CONFIG:Debug>:-g -O0>
    $<$<CONFIG:Release>:-O3>
)

# Add driver definitions
target_compile_definitions(lvgl_app PRIVATE
    LV_USE_DRAW_SW_ASM_HELIUM=0
)

# Exclude problematic assembly file
set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/lvgl/src/draw/sw/blend/helium/lv_blend_helium.S PROPERTIES LANGUAGE C EXCLUDE_FROM_ALL ON)