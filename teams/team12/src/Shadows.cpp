#include "Shadows.h"

#include "Lighting.h"
#include "Surfaces.h"

#include <algorithm>
#include <glm/gtc/constants.hpp>

namespace team12 {
namespace {

constexpr float receiverY = 0.154f;
constexpr GLuint shadowBit = 1u;
using Polygon = std::vector<glm::vec2>;

glm::mat4 projection(glm::vec4 light) {
    constexpr glm::vec4 plane{0, 1, 0, -receiverY};
    return glm::mat4(glm::dot(plane, light)) - glm::outerProduct(light, plane);
}

glm::vec2 project(const glm::mat4& matrix, glm::vec3 point) {
    const auto p = matrix * glm::vec4{point, 1};
    return glm::vec2{p.x, p.z} / p.w;
}

float turn(glm::vec2 a, glm::vec2 b, glm::vec2 c) {
    const auto ab = b - a, ac = c - a;
    return ab.x * ac.y - ab.y * ac.x;
}

Polygon convexHull(Polygon points) {
    std::sort(points.begin(), points.end(), [](const auto& a, const auto& b) {
        return a.x == b.x ? a.y < b.y : a.x < b.x;
    });
    Polygon hull;
    const auto push = [&](glm::vec2 point, std::size_t base) {
        while (hull.size() >= base + 2 && turn(hull[hull.size() - 2], hull.back(), point) <= 0.0f) {
            hull.pop_back();
        }
        hull.push_back(point);
    };
    for (const auto point : points) push(point, 0);
    const auto base = hull.size() - 1;
    for (std::size_t i = points.size() - 1; i > 0; --i) push(points[i - 1], base);
    hull.pop_back();
    return hull;
}

Polygon clip(Polygon polygon, glm::vec2 normal, float limit) {
    if (polygon.empty()) return polygon;
    Polygon result;
    auto previous = polygon.back();
    float previousSide = glm::dot(normal, previous) - limit;
    for (const auto point : polygon) {
        const float side = glm::dot(normal, point) - limit;
        if ((side <= 0.0f) != (previousSide <= 0.0f)) {
            result.push_back(glm::mix(previous, point, previousSide / (previousSide - side)));
        }
        if (side <= 0.0f) result.push_back(point);
        previous = point;
        previousSide = side;
    }
    return result;
}

void addProxy(std::vector<Polygon>& shadows, const Polygon& footprint, float top,
              const glm::mat4& matrix, const StadiumLayout& layout, const glm::vec4& light) {
    // At or above a positional light the homogeneous divide is singular or
    // points behind the light. The entrance pass only uses low nearby props.
    if (light.w != 0.0f && top >= light.y - 0.12f) return;
    Polygon points;
    points.reserve(2 * footprint.size());
    for (const auto point : footprint) {
        points.push_back(point);
        points.push_back(project(matrix, {point.x, top, point.y}));
    }
    auto polygon = convexHull(std::move(points));
    for (float sign : {-1.0f, 1.0f}) {
        polygon = clip(std::move(polygon), {sign, 0}, layout.plot.width * 0.5f);
        polygon = clip(std::move(polygon), {0, sign}, layout.plot.depth * 0.5f);
    }
    if (light.w != 0.0f) {
        // Keep the hard shadow inside the warm lamp's immediate light pool.
        const glm::vec2 center{light.x, light.z};
        for (int i = 0; i < 12; ++i) {
            const auto normal = ovalPoint({1, 1}, i * glm::two_pi<float>() / 12.0f);
            polygon = clip(std::move(polygon), normal, glm::dot(center, normal) + 10.0f);
        }
    }
    if (polygon.size() >= 3) shadows.push_back(std::move(polygon));
}

Polygon corners(Footprint box) {
    const auto low = box.center - box.size * 0.5f, high = box.center + box.size * 0.5f;
    return {low, {high.x, low.y}, high, {low.x, high.y}};
}

void drawSilhouettes(const std::vector<Polygon>& shadows) {
    for (const auto& polygon : shadows) {
        glBegin(GL_TRIANGLE_FAN);
        for (const auto p : polygon) glVertex3f(p.x, receiverY, p.y);
        glEnd();
    }
}

void composite(const std::vector<Polygon>& shadows, glm::vec3 tint, float opacity, bool hasStencil) {
    glPushAttrib(GL_ENABLE_BIT | GL_STENCIL_BUFFER_BIT | GL_COLOR_BUFFER_BIT |
                 GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(tint.r, tint.g, tint.b, opacity);
    if (hasStencil) {
        glEnable(GL_STENCIL_TEST);
        glStencilMask(shadowBit);
        glStencilFunc(GL_EQUAL, 0, shadowBit);
        glStencilOp(GL_KEEP, GL_KEEP, GL_INVERT);
    }
    drawSilhouettes(shadows);

    if (hasStencil) {
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
        glStencilFunc(GL_EQUAL, shadowBit, shadowBit);
        glStencilOp(GL_KEEP, GL_KEEP, GL_ZERO);
        drawSilhouettes(shadows);
    }
    glPopAttrib();
}

}  // namespace

void drawStadiumShadows(const StadiumLayout& layout, const citylab::Frame& frame,
                        glm::vec3 cartPosition, float night, bool hasStencil) {
    const float scale = layout.outerSize.x / 112.0f;
    const Footprint monument{layout.monument.center, {2.65f * scale, 2.65f * scale}};
    const float monumentTop = 3.08f * scale;
    const auto addMonument = [&](std::vector<Polygon>& shadows, const glm::mat4& matrix, const glm::vec4& light) {
        addProxy(shadows, corners(monument), monumentTop, matrix, layout, light);
    };
    if (frame.sunDirection.y > 0.0f) {
        const glm::vec4 sun{frame.sunDirection, 0.0f};
        const auto matrix = projection(sun);
        std::vector<Polygon> shadows;
        Polygon shell;
        for (int i = 0; i < 24; ++i) {
            const float a = i * glm::two_pi<float>() / 24.0f;
            const auto p = ovalPoint(layout.outerSize * 0.5f, a);
            const float yaw = glm::radians(layout.stadiumYawDegrees);
            shell.push_back(glm::vec2{layout.stadiumCenter.x, layout.stadiumCenter.z} +
                            glm::vec2{std::cos(yaw) * p.x + std::sin(yaw) * p.y,
                                      -std::sin(yaw) * p.x + std::cos(yaw) * p.y});
        }
        addProxy(shadows, shell, layout.shellSpringHeight, matrix, layout, sun);
        addProxy(shadows, corners(layout.fanShop), 4.2f * scale, matrix, layout, sun);
        addProxy(shadows, corners(layout.operationsCenter), 4.0f * scale, matrix, layout, sun);
        addProxy(shadows, corners(layout.ticketOffice), 3.0f * scale, matrix, layout, sun);
        addProxy(shadows, corners({{cartPosition.x, cartPosition.z}, {3.15f * scale, 1.45f * scale}}),
                 cartPosition.y + 1.55f * scale, matrix, layout, sun);
        addMonument(shadows, matrix, sun);
        composite(shadows, {0.06f, 0.09f, 0.15f},
                  0.32f * glm::smoothstep(0.0f, 0.12f, sun.y), hasStencil);
        if (showingNormals()) {
            const auto p = corners(monument).front();
            const auto target = project(matrix, {p.x, monumentTop, p.y});
            if (std::abs(target.x) < layout.plot.width * 0.5f &&
                std::abs(target.y) < layout.plot.depth * 0.5f) {
                drawSurfaceMarker({target.x, receiverY, target.y});
            }
        }
    }
    if (night > 0.0f) {
        const glm::vec4 lamp{entranceLampPosition(layout), 1.0f};
        const auto matrix = projection(lamp);
        std::vector<Polygon> shadows;
        addMonument(shadows, matrix, lamp);
        addProxy(shadows, corners(layout.ticketOffice), 3.0f * scale, matrix, layout, lamp);
        composite(shadows, {0.06f, 0.08f, 0.13f}, 0.43f * night, hasStencil);
    }
}

}  // namespace team12
