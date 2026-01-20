#pragma once

#include "core/Window.hpp"
#include "renderer/WallRenderer.hpp"
#include "renderer/Shader.hpp"
#include <memory>

class Engine {
public:
    Engine();
    ~Engine();

    void run();

private:
    std::unique_ptr<Window> window;
    std::unique_ptr<WallRenderer> wallRenderer;
    std::unique_ptr<Shader> shader;
};
