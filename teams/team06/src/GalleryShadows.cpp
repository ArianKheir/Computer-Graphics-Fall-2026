#include "GalleryShadows.h"
#include "CourtyardAnimation.h"
#include "GalleryLighting.h"

#include <algorithm>
#include <array>
#include <vector>

namespace team06 {
namespace {

using Polygon = std::vector<glm::vec2>;
constexpr float kReceiverY = 0.105f;

struct Projector {
    Vec light;
    bool directional;

    glm::vec2 project(const Vec& p) const {
        const Vec ray = directional ? -light : p - light;
        const Vec plane = p + ((kReceiverY - p.y) / ray.y) * ray;
        return {plane.x, plane.z};
    }
};

float turn(const glm::vec2& a, const glm::vec2& b, const glm::vec2& c) {
    const auto ab = b - a, ac = c - a;
    return ab.x * ac.y - ab.y * ac.x;
}

Polygon convexHull(Polygon points) {
    std::sort(points.begin(), points.end(), [](const auto& a, const auto& b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });
    Polygon hull;
    hull.reserve(points.size() * 2);
    for (const auto& p : points) {
        while (hull.size() >= 2 && turn(hull[hull.size() - 2], hull.back(), p) <= 0.0f)
            hull.pop_back();
        hull.push_back(p);
    }
    const auto lower = hull.size();
    for (auto i = points.rbegin() + 1; i != points.rend(); ++i) {
        while (hull.size() > lower && turn(hull[hull.size() - 2], hull.back(), *i) <= 0.0f)
            hull.pop_back();
        hull.push_back(*i);
    }
    hull.pop_back();
    return hull;
}

Polygon insidePlot(Polygon input, const citylab::PlotInfo& plot) {
    Polygon output;
    for (int axis : {0, 1}) {
        for (float sign : {-1.0f, 1.0f}) {
            if (input.empty()) return input;
            const float edge = sign * 0.5f * (axis == 0 ? plot.width : plot.depth);
            auto previous = input.back();
            for (const auto& next : input) {
                const bool keepPrevious = sign * (previous[axis] - edge) <= 0.0f;
                const bool keepNext = sign * (next[axis] - edge) <= 0.0f;
                if (keepPrevious != keepNext) {
                    const float t = (edge - previous[axis]) / (next[axis] - previous[axis]);
                    output.push_back(previous + t * (next - previous));
                }
                if (keepNext) output.push_back(next);
                previous = next;
            }
            output.swap(input);
            output.clear();
        }
    }
    return input;
}

class Shadows {
public:
    Shadows(const citylab::PlotInfo& plot, Projector projector) : plot_(plot), projector_(projector) {}

    void box(const Vec& low, const Vec& high) {
        std::array<Vec, 8> points;
        int i = 0;
        for (float x : {low.x, high.x})
            for (float y : {low.y, high.y})
                for (float z : {low.z, high.z})
                    points[i++] = {x, y, z};
        caster(points);
    }

    template <std::size_t N>
    void caster(const std::array<Vec, N>& vertices) {
        Polygon points;
        points.reserve(N);
        for (const auto& p : vertices)
            points.push_back(projector_.project(p));
        auto clipped = insidePlot(convexHull(std::move(points)), plot_);
        if (clipped.size() >= 3) polygons_.push_back(std::move(clipped));
    }

    void draw(float opacity) const {
        glPushAttrib(GL_ENABLE_BIT | GL_STENCIL_BUFFER_BIT | GL_COLOR_BUFFER_BIT |
                     GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glColor4f(0.022f, 0.029f, 0.047f, opacity);
        // Paint each ground pixel once, even where projected patches overlap.
        // Release the low stencil bit by replaying the recorded footprints.
        glEnable(GL_STENCIL_TEST);
        glStencilMask(1);
        glStencilFunc(GL_EQUAL, 0, 1);
        glStencilOp(GL_KEEP, GL_KEEP, GL_INCR);
        emit();
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
        glDisable(GL_DEPTH_TEST);
        glStencilFunc(GL_ALWAYS, 0, 1);
        glStencilOp(GL_ZERO, GL_ZERO, GL_ZERO);
        emit();
        glPopAttrib();
    }

private:
    void emit() const {
        glNormal3f(0, 1, 0);
        for (const auto& shape : polygons_) {
            glBegin(GL_TRIANGLE_FAN);
            for (auto i = shape.rbegin(); i != shape.rend(); ++i)
                glVertex3f(i->x, kReceiverY, i->y);
            glEnd();
        }
    }

    const citylab::PlotInfo& plot_;
    const Projector projector_;
    std::vector<Polygon> polygons_;
};

void drawSunShadows(const citylab::PlotInfo& plot, const Vec& sun, const glm::mat4& pose, bool marker) {
    if (sun.y <= 0.035f) return;
    const Projector projector{sun, true};
    Shadows shadows(plot, projector);
    // Hull proxies retain the three sloping roof profiles, the print room roof and the maze roof.
    for (float bay : {-18.0f, 0.0f, 18.0f}) {
        const float left = bay - 8.85f, right = bay + 8.85f;
        shadows.caster(std::array<Vec, 8>{{
            {left, 0, -38.05f}, {right, 0, -38.05f}, {left, 0, -13.25f}, {right, 0, -13.25f},
            {left, 9.0f, -38.05f}, {right, 11.6f, -38.05f},
            {left, 9.0f, -13.25f}, {right, 11.6f, -13.25f},
        }});
    }
    shadows.box({kPrintRoofMin.x, 0, kPrintRoofMin.z}, kPrintRoofMax);
    shadows.box({16.3f, 0, -4.1f}, {34.9f, 3.27f, 39.1f});
    for (const auto& panel : counterformShadowMesh()) {
        auto placed = panel;
        for (auto& vertex : placed)
            vertex = Vec(pose * glm::vec4(vertex, 1.0f));
        shadows.caster(placed);
    }
    shadows.draw(0.34f * glm::smoothstep(0.035f, 0.23f, sun.y));
    if (marker) {
        const auto corner = projector.project(kPrintRoofMax);
        if (std::abs(corner.x) < plot.width * 0.5f - 0.25f &&
            std::abs(corner.y) < plot.depth * 0.5f - 0.25f) {
            MatrixFrame frame;
            glTranslatef(corner.x, kReceiverY + 0.12f, corner.y);
            const Finish glow(Vec{0}, 0, {0.96f, 0.04f, 0.48f});
            color({0.88f, 0.16f, 0.53f});
            citylab::shapes::sphere(0.14f, 12, 8);
        }
    }
}

}  // namespace

void galleryShadows(const citylab::PlotInfo& plot, const citylab::Frame& frame,
                    const glm::mat4& counterformPose, float night, bool marker) {
    drawSunShadows(plot, frame.sunDirection, counterformPose, marker);
    if (night > 0) {
        Shadows shadow(plot, {kCourtLamp, false});
        shadow.box(kCourtPier - 0.5f * kCourtPierSize, kCourtPier + 0.5f * kCourtPierSize);
        shadow.draw(0.39f * night);
    }
}

}  // namespace team06
