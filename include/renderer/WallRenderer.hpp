//
// Created by Clément Marin on 20/01/2026.
//

#pragma once
#include <glm/vec3.hpp>
#include <world/MapData.hpp>

#include "glad/glad.h"

struct WallVertex {
    glm::vec3 position;
    glm::vec2 texCoords;
    glm::vec3 color;
};

class WallRenderer {
public:
    WallRenderer();
    ~WallRenderer();

    void setupMesh(const std::vector<LineDef>& linedefs, const std::vector<Sector>& sectors);
    void render();

private:
    GLuint VAO, VBO;
    int vertexCount;
};

