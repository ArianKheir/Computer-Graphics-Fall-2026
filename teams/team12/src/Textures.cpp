#include "Textures.h"

#include <algorithm>
#include <cmath>
#include <glm/gtc/constants.hpp>

namespace team12 {
namespace {

constexpr int size = 256;
constexpr float tau = glm::two_pi<float>();

enum class Pattern { Paving, Turf, Concrete, Roof, Stone, Cloth };

glm::vec3 pixel(Pattern pattern, int x, int y) {
    const float u = static_cast<float>(x) / size;
    const float v = static_cast<float>(y) / size;
    const unsigned grain = (static_cast<unsigned>(x) * 15731u) ^ (static_cast<unsigned>(y) * 789221u);
    const float noise = static_cast<float>((grain ^ (grain >> 9)) % 127u) / 126.0f - 0.5f;
    const float waves = std::sin(tau * (2 * u + 3 * v)) * std::sin(tau * (u - 4 * v));
    switch (pattern) {
        case Pattern::Paving: {
            const int row = y / 64;
            const int joint = (x + (row % 2) * 32) % 64;
            if (joint <= 1 || y % 64 <= 1) return glm::vec3{0.44f, 0.43f, 0.42f};
            return glm::vec3{0.70f, 0.69f, 0.66f} + (row % 3 - 1) * 0.019f + noise * 0.06f;
        }
        case Pattern::Turf:
            return glm::vec3{0.13f, 0.40f, 0.17f} +
                   glm::vec3{0.28f, 1.0f, 0.36f} * (0.023f * std::sin(tau * 2 * u) + 0.07f * noise);
        case Pattern::Concrete:
            if (x % 128 <= 1 || y <= 1) return glm::vec3{0.5f, 0.50f, 0.48f};
            return glm::vec3{0.72f, 0.71f, 0.68f} + (x < 128 ? 0.012f : -0.012f) +
                   0.024f * waves + 0.052f * noise;
        case Pattern::Roof: {
            const int rib = x % 32;
            const float seam = rib == 0 ? -0.19f : rib < 3 ? 0.16f : 0.0f;
            return glm::vec3{0.56f, 0.60f, 0.64f} + seam + 0.024f * noise;
        }
        case Pattern::Stone:
            return glm::vec3{0.66f, 0.61f, 0.55f} + 0.052f * waves + 0.081f * noise +
                   0.026f * std::sin(tau * (3 * v + 0.20f * std::sin(tau * u)));
        case Pattern::Cloth: {
            const float weave = ((x / 2 + y / 2) % 2 == 0 ? 0.028f : -0.028f);
            const float seam = (x % 64 < 2 || y < 3 || y >= size - 3) ? 0.08f : 0.0f;
            return glm::vec3{0.61f, 0.040f, 0.12f} * (1.0f + weave + noise * 0.085f + seam);
        }
    }
    return {};
}

GLuint makeTexture(citylab::Context& ctx, Pattern pattern, bool repeat = true) {
    std::vector<unsigned char> data(4 * size * size);
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const auto rgb = glm::clamp(pixel(pattern, x, y), 0.0f, 1.0f);
            const int offset = 4 * (y * size + x);
            for (int channel = 0; channel < 3; ++channel) {
                data[offset + channel] = static_cast<unsigned char>(rgb[channel] * 255.0f + 0.5f);
            }
            data[offset + 3] = 255;
        }
    }
    return ctx.createTexture(size, size, data.data(), {repeat, true, false});
}

}  // namespace

StadiumTextures makeStadiumTextures(citylab::Context& ctx) {
    return {makeTexture(ctx, Pattern::Paving), makeTexture(ctx, Pattern::Turf),
            makeTexture(ctx, Pattern::Concrete), makeTexture(ctx, Pattern::Roof),
            makeTexture(ctx, Pattern::Stone), makeTexture(ctx, Pattern::Cloth, false)};
}

void drawTexturedMesh(const Mesh& mesh, glm::vec3 fallbackColor, GLuint texture, glm::vec3 tint) {
    if (texture == 0 || showingNormals()) {
        drawMesh(mesh, fallbackColor);
        return;
    }
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    drawMesh(mesh, tint);
    glPopAttrib();
}

}  // namespace team12
