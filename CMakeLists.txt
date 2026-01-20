cmake_minimum_required(VERSION 3.20)
project(DoomDays)

set(CMAKE_CXX_STANDARD 20)

if(APPLE)
    list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew" "/usr/local")
endif()

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

include_directories(
        include
        external/include
        ${GLFW_INCLUDE_DIRS}
)

set(SOURCE_FILES
        src/main.cpp
        external/glad.c
)

add_executable(DoomDays ${SOURCE_FILES})

target_link_libraries(DoomDays PRIVATE
        glfw
        ${OPENGL_LIBRARIES}
)

if(APPLE)
    target_link_libraries(DoomDays PRIVATE "-framework Cocoa" "-framework IOKit" "-framework CoreVideo")
endif()