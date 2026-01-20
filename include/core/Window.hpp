#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>

class Window {
public:
    Window(int width, int height, const std::string& title);
    ~Window();

    bool shouldClose();
    void swapBuffers();
    void pollEvents();
    GLFWwindow* getNativeWindow() const;

private:
    GLFWwindow* window;
};
