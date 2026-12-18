cmake_minimum_required(VERSION 3.16)
project(lab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

add_library(generic_lib STATIC
    src/algorithms/SortableRecord.cpp
)

target_include_directories(generic_lib
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(generic_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(generic_cli
    cli/main.cpp
    cli/CliApplication.cpp
)

target_link_libraries(generic_cli PRIVATE generic_lib)
target_compile_options(generic_cli PRIVATE -Wall -Wextra -Wpedantic)

add_subdirectory(tests)
