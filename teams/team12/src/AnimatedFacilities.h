#pragma once

#include "Animation.h"
#include "Geometry.h"

namespace team12 {

struct EntryGateState {
    float degrees = 0;
    bool green = false;
};

EntryGateState sampleEntryGate(double seconds);

class AnimatedFacilities {
public:
    void init(citylab::Context& ctx, const StadiumLayout& layout);
    void reset();
    void update(const citylab::Frame& frame, bool toggleShutter, bool admit, bool requestVehicle);
    void draw(const StadiumLayout& layout, float night, double time) const;
    void drawGround(const StadiumLayout& layout, GLuint asphaltTexture) const;
    std::array<std::array<glm::vec3,2>,2> barrierSegments(const StadiumLayout& layout) const;
    glm::vec3 cartPosition(const StadiumLayout& layout) const;

private:
    EntryGateState entryGate_;
    EasedAngle shutter_;
    AngleKeyframes admission_;
    float admissionElapsed_ = 0.0f;
    float admissionBaseAngle_ = 0.0f;
    bool admissionActive_ = false;
    double parkingStart_ = 0.0;
    double nextParkingStart_ = 0.0;
    bool parkingActive_ = false;
    bool parkingRequested_ = false;
    float cartDistance_ = 0.0f;
    float barrierAngle_ = 0.0f;
    DisplayList validationPedestalLeft_, validationPedestalRight_;
    DisplayList turnstileRotor_;
    DisplayList cartBody_;
    DisplayList wheel_;
};

}  // namespace team12
