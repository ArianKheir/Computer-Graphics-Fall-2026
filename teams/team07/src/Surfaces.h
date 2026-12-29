#pragma once

#include "Geometry.h"

namespace team07::surface {
using V = glm::vec3;
constexpr V white{1.0f};
constexpr V dark{0.085f, 0.096f, 0.11f};
constexpr V steel{0.37f, 0.40f, 0.42f};

// Interior surfaces use baked colour gradients so they stay lit after sunset.
inline void quad(GLuint tex, V p, V u, V v, V low, V high, float repeatX = 1, float repeatY = 1, float s = 0,
                 float t = 0, bool reverse = false) {
    if (tex) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex);
    }
    const V n = glm::normalize(glm::cross(u, v)) * (reverse ? -1.f : 1.f);
    const auto vertex = [&](V point, V color, float x, float y) {
        glColor3fv(&color.x);
        glTexCoord2f(s + x, t + y);
        glVertex3fv(&point.x);
    };
    glNormal3fv(&n.x);
    glBegin(GL_QUADS);
    vertex(p, low, 0, 0);
    if (reverse)
        vertex(p + v, high, 0, repeatY);
    else
        vertex(p + u, low, repeatX, 0);
    vertex(p + u + v, high, repeatX, repeatY);
    if (reverse)
        vertex(p + u, low, repeatX, 0);
    else
        vertex(p + v, high, 0, repeatY);
    glEnd();
    if (tex) glDisable(GL_TEXTURE_2D);
}

inline void horizontal(GLuint tex, float x, float y, float z, float w, float d, V color, float pitch, bool ceiling = false) {
    quad(tex, {x - w / 2, y, z - d / 2}, {w, 0, 0}, {0, 0, d}, color, color, w / pitch, d / pitch, 0, 0, !ceiling);
}

inline void block(V center, V size, V color, GLuint tex = 0, float pitch = 1.5f) {
    const V a = center - size * 0.5f;
    const V x{size.x, 0, 0}, y{0, size.y, 0}, z{0, 0, size.z};
    quad(tex, a + z, x, y, color * .72f, color * .98f, size.x / pitch, size.y / pitch);
    quad(tex, a, x, y, color * .68f, color * .91f, size.x / pitch, size.y / pitch, 0, 0, true);
    quad(tex, a, z, y, color * .59f, color * .84f, size.z / pitch, size.y / pitch);
    quad(tex, a + x, z, y, color * .64f, color * .88f, size.z / pitch, size.y / pitch, 0, 0, true);
    quad(tex, a + y, x, z, color, color, size.x / pitch, size.z / pitch, 0, 0, true);
    if (a.y > .02f) quad(0, a, x, z, color * .49f, color * .49f);
}
}  // namespace team07::surface
