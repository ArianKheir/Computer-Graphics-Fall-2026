#include "GalleryLighting.h"

#include <array>

namespace team06 {
namespace {

struct Lamp {
    Vec ambient;
    Vec diffuse;
    Vec specular;
    float linear;
    float quadratic;
};

constexpr Lamp kHallLight{{0.18f, 0.10f, 0.055f}, {1.0f, 0.73f, 0.45f},
                          {1.0f, 0.82f, 0.56f}, 0.035f, 0.0030f};
constexpr Lamp kPrintLight{{0.085f, 0.105f, 0.11f}, {0.72f, 0.88f, 0.94f},
                           {0.80f, 0.91f, 1.0f}, 0.045f, 0.0040f};
constexpr Lamp kCourtLight{{0.12f, 0.077f, 0.035f}, {1.0f, 0.80f, 0.55f},
                           {1.0f, 0.91f, 0.73f}, 0.04f, 0.0060f};
constexpr Lamp kMovingLight{{0.035f, 0.078f, 0.084f}, {0.31f, 0.82f, 0.94f},
                            {0.42f, 0.93f, 1.0f}, 0.025f, 0.0050f};

void lamp(GLenum id, const Lamp& source, const Vec& position, float level, bool noAmbient) {
    const auto setColor = [&](GLenum parameter, const Vec& value, float scale) {
        const GLfloat rgba[]{value.r * scale, value.g * scale, value.b * scale, 1.0f};
        glLightfv(id, parameter, rgba);
    };
    setColor(GL_AMBIENT, source.ambient, noAmbient ? 0.0f : level);
    setColor(GL_DIFFUSE, source.diffuse, level);
    setColor(GL_SPECULAR, source.specular, level);
    const GLfloat at[]{position.x, position.y, position.z, 1.0f};
    glLightfv(id, GL_POSITION, at);
    glLightf(id, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(id, GL_LINEAR_ATTENUATION, source.linear);
    glLightf(id, GL_QUADRATIC_ATTENUATION, source.quadratic);
    glLightf(id, GL_SPOT_CUTOFF, 180.0f);
    glEnable(id);
}

void lenses(float level, const Vec& tint, const Vec& base) {
    Finish emission(Vec{0}, 0, tint * (0.008f + level * 0.76f));
    block(base, {0.09f, 2.58f, 0.08f}, tint * 0.48f);
    block(base + Vec{0.0f, 1.33f, 0.0f}, {0.52f, 0.09f, 0.10f}, tint * 0.54f);
}

}  // namespace

float nightLevel(float daylight) {
    return 1.0f - glm::smoothstep(0.10f, 0.52f, daylight);
}

void galleryLights(float level, const Vec& movingLamp, const LightingStudy& study) {
    if (level <= 0.0f) return;
    lamp(GL_LIGHT1, kHallLight, kHallLamp, level, study.noAmbient);
    lamp(GL_LIGHT2, kPrintLight, kPrintLamp, level, study.noAmbient);
    lamp(GL_LIGHT3, kCourtLight, kCourtLamp, level, study.noAmbient);
    lamp(GL_LIGHT4, kMovingLight, movingLamp, level, study.noAmbient);
    const Vec axis = study.verticalSpot ? Vec{0, -1, 0} : glm::normalize(kCourtAim - kCourtLamp);
    const GLfloat direction[]{axis.x, axis.y, axis.z};
    glLightfv(GL_LIGHT3, GL_SPOT_DIRECTION, direction);
    glLightf(GL_LIGHT3, GL_SPOT_CUTOFF, study.wideSpot ? 49.0f : 32.0f);
    glLightf(GL_LIGHT3, GL_SPOT_EXPONENT, study.evenSpot ? 0.0f : 8.0f);
}

void drawWayfinding(float level) {
    // Beds of muted path markers lead from the gate to the three exhibits.
    {
        Finish emission(Vec{0}, 0, kAmberLens * (0.005f + 0.34f * level));
        for (const float side : {-1.0f, 1.0f}) {
            for (float z : {47.5f, 44.5f, 40.5f, 35.8f, 30.5f, 25.0f, 19.5f, 13.0f, 6.5f, 0.0f, -6.5f}) {
                const float x = side * (z >= 40.5f ? 3.9f : 4.5f + 0.22f * (40.5f - z));
                surface(x, 0.127f, z, 0.48f, 0.19f, kAmberLens * 0.50f);
            }
        }
        for (float x : {-27.6f, -25.0f, -22.4f, -19.8f, -17.2f, -14.6f}) {
            surface(x, 0.127f, 15.1f, 0.40f, 0.17f, kAmberLens * 0.50f);
        }
        block({0, 4.83f, -8.96f}, {3.55f, 0.06f, 0.08f}, kAmberLens * 0.65f);
        block(kCourtLamp + Vec{0.12f, 0.012f, 0}, {0.32f, 0.09f, 0.26f}, kAmberLens * 0.62f);
        for (float x : {-2.15f, 2.15f}) {
            block({x, 0.74f, 26.10f}, {1.35f, 0.06f, 0.09f}, kAmberLens * 0.58f);
        }
    }
    for (float x : {-29.48f, -27.13f})
        lenses(level, kIvoryLens, {x, 1.69f, 12.68f});
    for (float x : {22.10f, 24.60f})
        lenses(level, kMintLens, {x, 1.43f, 39.22f});
    for (float x : {-2.89f, 2.89f})
        lenses(level, kAmberLens, {x, 1.50f, -12.47f});
    {
        Finish emission(Vec{0}, 0, kMintLens * (0.008f + 0.52f * level));
        for (int panel = 0; panel < 4; ++panel)
            surface(23.35f, 0.13f, 40.0f + panel * 0.68f, 1.80f, 0.14f, kMintLens * 0.37f);
    }
}

void drawPrintGlass(float level, const Vec& camera) {
    // The panes are coplanar and disjoint. Opaque mullions and furnishings have already written depth.
    const Finish glass({0.36f, 0.42f, 0.48f}, 12, kMintLens * (0.27f * level));
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    const float z = 12.31f;
    const float side = camera.z >= z ? 1.0f : -1.0f;
    glBegin(GL_QUADS);
    glNormal3f(0, 0, side);
    glColor4f(0.40f, 0.66f, 0.61f, 0.29f + 0.09f * level);
    for (int i = 0; i < 6; ++i) {
        const float left = -26.92f + 1.68f * i;
        const float right = left + 1.56f;
        const float a = side > 0 ? left : right, b = side > 0 ? right : left;
        glVertex3f(a, 1.42f, z); glVertex3f(b, 1.42f, z);
        glVertex3f(b, 3.50f, z); glVertex3f(a, 3.50f, z);
    }
    glEnd();
    glPopAttrib();
}

}  // namespace team06
