cmake_minimum_required(VERSION 3.20)
project(DoomDays)

set(CMAKE_CXX_STANDARD 20)

if(APPLE)
    list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew" "/usr/local")
endif()

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

set(ENGINE_SOURCES
        src/main.cpp
        src/core/Engine.cpp
        src/core/Window.cpp
        src/renderer/WallRenderer.cpp
        src/renderer/Shader.cpp
        external/glad.c
)

add_executable(DoomDays ${ENGINE_SOURCES})

target_include_directories(DoomDays PRIVATE
        include
        external/include
        ${GLFW_INCLUDE_DIRS}
        ${GLM_INCLUDE_DIRS}
)

target_link_libraries(DoomDays PRIVATE
        glfw
        glm::glm
        ${OPENGL_LIBRARIES}
)

if(APPLE)
    target_link_libraries(DoomDays PRIVATE
            "-framework Cocoa"
            "-framework IOKit"
            "-framework CoreVideo"
            "-framework OpenGL"
    )
endif()