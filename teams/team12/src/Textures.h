#pragma once

#include "Geometry.h"

namespace team12 {

struct StadiumTextures {
    GLuint paving = 0;
    GLuint turf = 0;
    GLuint concrete = 0;
    GLuint roof = 0;
    GLuint stone = 0;
    GLuint cloth = 0;
};

StadiumTextures makeStadiumTextures(citylab::Context& ctx);
void drawTexturedMesh(const Mesh& mesh, glm::vec3 fallbackColor, GLuint texture, glm::vec3 tint = glm::vec3{1.0f});

}  // namespace team12
