#pragma once

#include "Geometry.h"

namespace team07 {
inline constexpr int kScrantonLevel = 1;

struct Finishes;
void drawScrantonOffice(const Finishes& f);
void addScrantonColliders(citylab::Context& ctx, const glm::vec3& levelOrigin);

}  // namespace team07
