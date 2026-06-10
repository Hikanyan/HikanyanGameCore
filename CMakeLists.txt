cmake_minimum_required(VERSION 3.20)

project(HikanyanGameCore VERSION 0.1.0 LANGUAGES CXX)

option(HIKANYAN_GAME_CORE_BUILD_TESTS "Build HikanyanGameCore tests" ON)

add_library(hikanyan_game_core
    src/debug.cpp
    src/game_object.cpp
    src/scene_manager.cpp
)

add_library(Hikanyan::GameCore ALIAS hikanyan_game_core)

target_compile_features(hikanyan_game_core PUBLIC cxx_std_20)

target_include_directories(hikanyan_game_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

if(MSVC)
    target_compile_options(hikanyan_game_core PUBLIC /utf-8 PRIVATE /W4 /permissive-)
else()
    target_compile_options(hikanyan_game_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(HIKANYAN_GAME_CORE_BUILD_TESTS)
    enable_testing()
    add_executable(hikanyan_game_core_tests tests/library_tests.cpp)
    target_link_libraries(hikanyan_game_core_tests PRIVATE Hikanyan::GameCore)
    add_test(NAME hikanyan_game_core_tests COMMAND hikanyan_game_core_tests)
endif()
