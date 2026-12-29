#pragma once

#include <citylab/CityLab.h>

#include "Interiors.h"

namespace team07 {
inline constexpr float kTowerHalfWidth = 8.0f;

constexpr float roofHeight(bool north) { return (north ? 35.81f : 35.64f) - kPodium; }

struct Motion;
struct Views;
struct Tower {
    glm::vec3 position;
    bool north;
};

void drawTower(const Tower& tower, const citylab::Frame& frame, const Finishes& finishes, const Motion& m,
               const Views& views, float night);
void addTowerColliders(citylab::Context& ctx, const Tower& tower);

}  // namespace team07
