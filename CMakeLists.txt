cmake_minimum_required(VERSION 3.12.4)
project(lvgl C CXX)

# -------------------------------
# Basic language setup
# -------------------------------
set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -------------------------------
# Output paths
# -------------------------------
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)
set(WORKING_DIRECTORY ${PROJECT_SOURCE_DIR})

# -------------------------------
# Find SDL2 (required for PC)
# -------------------------------
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

include_directories(${SDL2_INCLUDE_DIRS})
link_directories(${SDL2_LIBRARY_DIRS})


# -------------------------------
# Find FreeType
# -------------------------------
find_package(Freetype REQUIRED)

# -------------------------------
# Find HarfBuzz (via pkg-config)
# -------------------------------
find_package(PkgConfig REQUIRED)
pkg_check_modules(HARFBUZZ REQUIRED harfbuzz)

# -------------------------------
# Include directories
# -------------------------------
include_directories(
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/src/hal
    ${SDL2_INCLUDE_DIRS}
    ${FREETYPE_INCLUDE_DIRS}
    ${HARFBUZZ_INCLUDE_DIRS}
)

# -------------------------------
# Add LVGL subdirectory
# -------------------------------
add_subdirectory(lvgl)

# -------------------------------
# Main source files
# -------------------------------
set(MAIN_SOURCES
    src/main.c
    src/hal/hal.c
    src/mouse_cursor_icon.c
    src/hb_shaper.c
    src/hb_render_lvgl.c
    src/lv_hb_canvas_label.c
)

# -------------------------------
# Libraries to link
# -------------------------------
set(MAIN_LIBS
    lvgl
    lvgl::examples
    lvgl::demos
    lvgl::thorvg
	${SDL2_LIBRARIES}
    ${FREETYPE_LIBRARIES}
    ${HARFBUZZ_LIBRARIES}
)


# POSIX libs for MinGW
if(NOT MSVC)
    list(APPEND MAIN_LIBS m pthread)
endif()

# -------------------------------
# Create executable
# -------------------------------
add_executable(main ${MAIN_SOURCES})
target_compile_definitions(main PRIVATE LV_CONF_INCLUDE_SIMPLE)
target_link_libraries(main ${MAIN_LIBS})

# -------------------------------
# Ensure console output on Windows
# -------------------------------
if (WIN32)
    if (MSVC)
        target_link_options(main PRIVATE "/SUBSYSTEM:CONSOLE")
    else()
        target_link_options(main PRIVATE "-mconsole")
    endif()
endif()

# -------------------------------
# Debug warnings (optional)
# -------------------------------
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "Debug mode enabled")

    target_compile_options(lvgl PRIVATE
        -Wall
        -Wextra
        -Wshadow
        -Wundef
        -Wuninitialized
        -Wfloat-conversion
        -Wstrict-aliasing
    )
endif()
