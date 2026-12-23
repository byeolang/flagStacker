CMAKE_MINIMUM_REQUIRED(VERSION 3.14)

message("building ${CMAKE_CURRENT_SOURCE_DIR}...")

add_subdirectory(flagStacker)

if(PROJECT_IS_TOP_LEVEL AND NOT EMSCRIPTEN AND NOT CMAKE_SYSTEM_NAME STREQUAL Windows)
    add_subdirectory(test)
endif()
