#include "core/Engine.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

Engine::Engine() {
    window = std::make_unique<Window>(800, 600, "Doom Engine");

    // Define Data
    std::vector<Sector> sectors = { {0.0f, 5.0f, {1.0f, 0.0f, 0.0f}} };
    std::vector<LineDef> linedefs = {
        {{-5, -5}, { 5, -5}, 0},
        {{ 5, -5}, { 5,  5}, 0},
        {{ 5,  5}, {-5,  5}, 0},
        {{-5,  5}, {-5, -5}, 0}
    };

    wallRenderer = std::make_unique<WallRenderer>();
    wallRenderer->setupMesh(linedefs, sectors);

    shader = std::make_unique<Shader>("../assets/shaders/wall.vert", "../assets/shaders/wall.frag");

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
}

Engine::~Engine() {
}

void Engine::run() {
    while (!window->shouldClose()) {
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 2.5f, 15.0f), glm::vec3(0.0f, 2.5f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);

        shader->use();
        shader->setMat4("view", view);
        shader->setMat4("projection", projection);

        wallRenderer->render();

        window->swapBuffers();
        window->pollEvents();
    }
}
