#pragma once

#include "Geometry.h"

namespace team12 {

void drawStadiumShadows(const StadiumLayout& layout, const citylab::Frame& frame,
                        glm::vec3 cartPosition, float night, bool hasStencil);

}  // namespace team12
