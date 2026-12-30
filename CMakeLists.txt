cmake_minimum_required(VERSION 3.15)

project(hombrebomba
    VERSION 1.0.0
    DESCRIPTION "Juego de bombas en C++ con raylib"
    LANGUAGES CXX C
)

message("Sistema: ${CMAKE_SYSTEM_NAME} - Compilador: ${CMAKE_CXX_COMPILER_ID}")

include(FetchContent)

find_package(raylib)

if (NOT raylib_FOUND)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.0
    )

    FetchContent_MakeAvailable(raylib)
endif()

# Activa CTest: sin esto se ignoran los add_test() de tests/CMakeLists.txt
enable_testing()

add_subdirectory(src)
add_subdirectory(tests)

add_executable(hombrebomba src/main.cpp)

target_link_libraries(hombrebomba PRIVATE hombrebomba_core)

set_target_properties(hombrebomba PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin
)
