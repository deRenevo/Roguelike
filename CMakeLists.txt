cmake_minimum_required(VERSION 3.23)

project(Roguelike)

add_custom_target(Roguelike ALL DEPENDS Game)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
            "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif ()

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.0
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

option(ROGUELIKE_ENABLE_TRACY "Enable Tracy profiler integration" ON)

if (ROGUELIKE_ENABLE_TRACY)
    set(TRACY_ENABLE ON CACHE BOOL "" FORCE)
    set(TRACY_ON_DEMAND ON CACHE BOOL "" FORCE)

    FetchContent_Declare(
            tracy
            GIT_REPOSITORY https://github.com/wolfpld/tracy.git
            GIT_TAG v0.15.1
            GIT_SHALLOW TRUE
    )

    FetchContent_MakeAvailable(tracy)
endif ()

include(${CMAKE_CURRENT_SOURCE_DIR}/BuildSettings.cmake)

add_subdirectory(Engine)
add_subdirectory(Game)

find_package(Python3 COMPONENTS Interpreter QUIET)

if (Python3_Interpreter_FOUND)
    add_custom_target(format
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/Tools/format_sources.py"
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            COMMENT "Formatting Engine and Game sources"
            VERBATIM
    )
else ()
    message(STATUS "Formatting target is disabled: Python 3 interpreter was not found")
endif ()
