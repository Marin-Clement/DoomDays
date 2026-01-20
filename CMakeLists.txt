cmake_minimum_required(VERSION 3.20)
project(DoomDays)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

set(SOURCE_FILES
        src/main.cpp
        external/glad.c
)

if(APPLE)
    include_directories(/opt/homebrew/include)
    include_directories(/usr/local/include)
endif()

add_executable(DoomDays ${SOURCE_FILES})

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

target_link_libraries(DoomDays PUBLIC
        glfw
        ${OPENGL_LIBRARIES}
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
)