file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
)

file(GLOB_RECURSE GAME_HEADERS CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.hpp"
)

configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/GameBuildConfig.h.in
        ${CMAKE_CURRENT_SOURCE_DIR}/GameBuildConfig.h
)

add_executable(Game main.cpp)

target_sources(Game PRIVATE
        ${GAME_SOURCES}
        ${GAME_HEADERS}
)

target_include_directories(Game PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Source/Public
        ${CMAKE_SOURCE_DIR}/Engine/Source/Public
)

target_sources(Game PRIVATE
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES ${CMAKE_CURRENT_SOURCE_DIR}/GameBuildConfig.h
)

target_link_libraries(Game PRIVATE
        Engine
        raylib
)

if (TARGET Tracy::TracyClient)
    target_link_libraries(Game PRIVATE Tracy::TracyClient)
endif ()

target_compile_definitions(Game PRIVATE 
        GAME_BUILD
)

set_target_properties(Game PROPERTIES
        CXX_STANDARD 26
        CXX_STANDARD_REQUIRED ON
)
        
add_custom_command(TARGET Game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/Assets"
        "$<TARGET_FILE_DIR:Game>/Assets"
)