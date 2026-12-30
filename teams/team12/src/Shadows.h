#pragma once

#include "Landscape.h"
#include "Pitch.h"

namespace team12 {

void drawStadiumShadows(const StadiumLayout& layout, const StadiumGrounds& grounds, const citylab::Frame& frame,
                        glm::vec3 cartPosition, const std::array<std::array<glm::vec3,2>,2>& barriers,
                        glm::vec3 craneHead, float night, bool hasStencil);
void drawPitchShadows(const StadiumLayout& layout, const PitchScene& pitch, glm::vec3 craneHead,
                      float night, bool hasStencil);

}  // namespace team12
