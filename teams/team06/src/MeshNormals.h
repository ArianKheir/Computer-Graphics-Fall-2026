#pragma once

#include <citylab/CityLab.h>

namespace team06 {

// The same authored vertices feed the mesh and the N-key overlay.
class NormalOverlay {
public:
    NormalOverlay();
    ~NormalOverlay();
    NormalOverlay(const NormalOverlay&) = delete;
    NormalOverlay& operator=(const NormalOverlay&) = delete;
};

bool drawingNormalOverlay();
void meshBegin(GLenum primitive);
void meshEnd();
void meshNormal(float x, float y, float z);
void meshVertex(float x, float y, float z);

}  // namespace team06
