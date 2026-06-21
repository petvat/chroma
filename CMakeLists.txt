cmake_minimum_required(VERSION 3.20)
project(Chroma LANGUAGES C)

set(CMAKE_C_STANDARD 11)

enable_testing()

# -------------------------------------------
# Dependencies 
# -------------------------------------------
find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)

# -------------------------------------------
# Src
# -------------------------------------------
file(GLOB_RECURSE SOURCE_FILES
    CONFIGURE_DEPENDS
    src/core/*.c
    src/platform/*.c
    src/audio/*.c
    src/ui/*.c
    src/utils/*.c
)

# -------------------------------------------
# Unity
# -------------------------------------------

file(GLOB_RECURSE SOURCE_FILES
    CONFIGURE_DEPENDS
    src/core/*.c
    src/platform/*.c
    src/audio/*.c
    src/ui/*.c
    src/utils/*.c
)
# -------------------------------------------
# Unity
# -------------------------------------------
include(FetchContent)
FetchContent_Declare(
    Unity
    GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
    GIT_TAG v2.6.1
)
FetchContent_MakeAvailable(Unity)

add_library(unity_fixture STATIC
    ${unity_SOURCE_DIR}/src/unity.c
    ${unity_SOURCE_DIR}/extras/fixture/src/unity_fixture.c
    ${unity_SOURCE_DIR}/extras/memory/src/unity_memory.c
)
target_include_directories(unity_fixture PUBLIC
    ${unity_SOURCE_DIR}/src
    ${unity_SOURCE_DIR}/extras/fixture/src
    ${unity_SOURCE_DIR}/extras/memory/src
)

# -----------------------------------------
# Core library
# -----------------------------------------

add_library(chroma_lib ${SOURCE_FILES})

target_include_directories(chroma_lib PUBLIC
    src
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_TTF_INCLUDE_DIRS}
)

target_link_libraries(chroma_lib PUBLIC
    ${SDL2_LIBRARIES}
    ${SDL2_TTF_LIBRARIES}
    m
)

# -----------------------------------------
# Main
# -----------------------------------------

add_executable(chroma src/main.c)

target_link_libraries(chroma PRIVATE chroma_lib)

# -----------------------------------------
# Tests
# -----------------------------------------

file(GLOB_RECURSE TEST_SOURCES
    CONFIGURE_DEPENDS
    tests/*_test.c
    tests/*_Runner.c
)


add_executable(tests
    tests/test_runners/all_tests.c
    ${TEST_SOURCES}
)

target_include_directories(tests PRIVATE
    src
)

target_link_libraries(tests PRIVATE
    chroma_lib
    unity_fixture
)

add_test(NAME all_tests COMMAND tests)

