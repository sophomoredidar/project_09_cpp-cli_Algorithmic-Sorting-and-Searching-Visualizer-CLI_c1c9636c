cmake_minimum_required(VERSION 3.16)
project(SortingVisualizer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(BUILD_SHARED_LIBS "Build shared libraries instead of static" OFF)
option(ENABLE_DEBUG_OUTPUT "Enable debug output and verbose logging" OFF)
option(WITH_TESTS "Build test suite if available" OFF)

# Compiler flags for all configurations
add_compile_options(-Wall -Wextra -pedantic)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wconversion -Wsign-conversion -Wunused-parameter)
endif()

# Debug-specific settings
set(CMAKE_DEBUG_POSTFIX d)
if(ENABLE_DEBUG_OUTPUT OR CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(DEBUG_MODE)
    if(MSVC)
        add_compile_options(/Od /Zi)
    else()
        add_compile_options(-O0 -g3)
    endif()
endif()

# Release optimization settings
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    if(MSVC)
        add_compile_options(/O2 /Ob1 /Oi)
    else()
        add_compile_options(-O3 -DNDEBUG)
    endif()
endif()

# Create library for algorithm declarations
add_library(algorithm STATIC include/algorithm.hpp)
target_include_directories(algorithm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Create visualization header as a separate interface target
add_library(visualizer_interface INTERFACE include/visualizer.hpp)
target_include_directories(visualizer_interface INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Main executable with all modules
add_executable(sorting_visualizer main.cpp src/sorting/bubble_sort.cpp src/sorting/quick_sort.cpp 
    src/sorting/merge_sort.cpp src/searching/binary_search.cpp src/searching/linear_search.cpp
    src/output/console_renderer.cpp src/data/array_manager.cpp)

# Link algorithm library to executable
target_link_libraries(sorting_visualizer PRIVATE algorithm)

# Add include directories for all source files
target_include_directories(sorting_visualizer PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src/sorting
    ${CMAKE_CURRENT_SOURCE_DIR}/src/searching
    ${CMAKE_CURRENT_SOURCE_DIR}/src/output
    ${CMAKE_CURRENT_SOURCE_DIR}/src/data)

# Set properties for the executable
set_target_properties(sorting_visualizer PROPERTIES
    CXX_STANDARD 17
    CXX_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
)

# Install rules (optional, can be commented out if not needed)
install(TARGETS sorting_visualizer DESTINATION bin)
install(FILES include/algorithm.hpp include/visualizer.hpp include/config.hpp 
        DESTINATION include/sorting-visualizer/include)