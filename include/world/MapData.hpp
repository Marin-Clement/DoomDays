//
// Created by Clément Marin on 20/01/2026.
//

#pragma once

#include <glm/glm.hpp>
#include <vector>

struct Sector {
    float floorHeight;
    float ceilingHeight;
    glm::vec3 sectorColor;
};

struct LineDef {
    glm::vec2 start;
    glm::vec2 end;
    int sectorID;
};

struct Map {
    std::vector<Sector> sectors;
    std::vector<LineDef> linedefs;
};
