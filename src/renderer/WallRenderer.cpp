//
// Created by Clément Marin on 20/01/2026.
//

#include "renderer/WallRenderer.hpp"
#include <cstddef>

WallRenderer::WallRenderer() : VAO(0), VBO(0), vertexCount(0) {}

WallRenderer::~WallRenderer() {
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);
}

void WallRenderer::setupMesh(const std::vector<LineDef>& linedefs, const std::vector<Sector>& sectors) {
    std::vector<WallVertex> vertices;

    for (const auto& line : linedefs) {
        Sector sec = sectors[line.sectorID];

        // Créer un Quad
        glm::vec3 v1 = {line.start.x, sec.floorHeight, line.start.y};
        glm::vec3 v2 = {line.end.x, sec.floorHeight, line.end.y};
        glm::vec3 v3 = {line.end.x, sec.ceilingHeight, line.end.y};
        glm::vec3 v4 = {line.start.x, sec.ceilingHeight, line.start.y};

        // Triangle 1
        vertices.push_back({v1, {0.0f, 0.0f}});
        vertices.push_back({v2, {1.0f, 0.0f}});
        vertices.push_back({v3, {1.0f, 1.0f}});

        // Triangle 2
        vertices.push_back({v1, {0.0f, 0.0f}});
        vertices.push_back({v3, {1.0f, 1.0f}});
        vertices.push_back({v4, {0.0f, 1.0f}});
    }

    vertexCount = static_cast<int>(vertices.size());

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(WallVertex), vertices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(WallVertex), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(WallVertex), (void*)offsetof(WallVertex, texCoords));

    glBindVertexArray(0);
}

void WallRenderer::render() {
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}