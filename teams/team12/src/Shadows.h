#pragma once

#include "Landscape.h"

namespace team12 {

void drawStadiumShadows(const StadiumLayout& layout, const StadiumGrounds& grounds, const citylab::Frame& frame,
                        glm::vec3 cartPosition, float night, bool hasStencil);

}  // namespace team12
