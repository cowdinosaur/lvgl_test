cmake_minimum_required(VERSION 3.16)
project(lvgl_rpi_experiment)

set(CMAKE_C_STANDARD 99)

# Set build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# LVGL configuration
set(LV_CONF_PATH ${CMAKE_CURRENT_SOURCE_DIR}/lv_conf.h)

# Include LVGL
add_subdirectory(lvgl)

# Include drivers
add_subdirectory(lv_drivers)

# Create executable
add_executable(lvgl_app
    src/main.c
    src/app.c
    src/app.h
)

# Link libraries
target_link_libraries(lvgl_app
    lvgl::lvgl
    lv_drivers
    m
)

# Include directories
target_include_directories(lvgl_app PRIVATE
    src
)

# Compiler flags
target_compile_options(lvgl_app PRIVATE
    -Wall
    -Wextra
    $<$<CONFIG:Debug>:-g -O0>
    $<$<CONFIG:Release>:-O3>
)