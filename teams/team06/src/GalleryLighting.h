#pragma once

#include "GalleryGeometry.h"

namespace team06 {

inline constexpr Vec kHallLamp{0, 4.65f, -8.0f};
inline constexpr Vec kPrintLamp{-27.6f, 4.10f, 14.5f};
inline constexpr Vec kCourtLamp{6.5f, 4.6f, 42.0f};
inline constexpr Vec kCourtAim{9.3f, 0.0f, 42.35f};
inline constexpr Vec kCourtPier{11.8f, 0.75f, 42.3f};
inline constexpr Vec kCourtPierSize{0.56f, 1.50f, 0.56f};

inline constexpr Vec kPavingTint{0.90f, 0.88f, 0.83f};
inline constexpr Vec kPavingWarm{0.76f, 0.66f, 0.51f};
inline constexpr Vec kBasalt{0.21f, 0.23f, 0.26f};
inline constexpr Vec kCeramicHighlight{0.39f, 0.42f, 0.44f};
inline constexpr float kCeramicShininess = 12.0f;
inline constexpr Vec kPolishedHighlight{0.91f, 0.93f, 0.97f};
inline constexpr float kPolishedShininess = 90.0f;
inline constexpr Vec kAmberLens{1.0f, 0.56f, 0.25f};
inline constexpr Vec kIvoryLens{0.95f, 0.91f, 0.69f};
inline constexpr Vec kMintLens{0.28f, 0.84f, 0.83f};

struct LightingStudy {
    bool noAmbient = false;
    bool verticalSpot = false;
    bool wideSpot = false;
    bool evenSpot = false;
};

float nightLevel(float daylight);
void galleryLights(float level, const Vec& movingLamp, const LightingStudy& study);
void drawWayfinding(float level);
void drawPrintGlass(float level, const Vec& camera);

}  // namespace team06
