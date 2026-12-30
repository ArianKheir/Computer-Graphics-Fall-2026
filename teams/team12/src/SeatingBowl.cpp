#include "Materials.h"
#include "Seating.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <random>
#include <utility>
#include <glm/gtc/constants.hpp>

namespace team12 {
namespace {

constexpr float panBackOffset = 0.15f;
constexpr std::array<glm::vec3, 8> spectatorColors{{
    {0.82f, 0.065f, 0.13f}, {0.57f, 0.025f, 0.09f}, {0.85f, 0.83f, 0.77f},
    {0.14f, 0.20f, 0.29f}, {0.30f, 0.27f, 0.29f},
    {0.81f, 0.60f, 0.46f}, {0.57f, 0.37f, 0.25f}, {0.38f, 0.24f, 0.17f},
}};
constexpr glm::vec3 panNormal{0.0f, 1.0f, 0.0f};
constexpr float maxTreadSliceAngle = 0.28f;

void registerTread(citylab::Context& ctx, const StadiumLayout& layout,
                   const std::array<glm::vec2, 4>& points, float height) {
    glm::vec2 low = points[0], high = points[0];
    for (const auto point : points) {
        low = glm::min(low, point);
        high = glm::max(high, point);
    }
    // A wedge's axis-aligned SDK collider can reach farther infield than its mesh.
    // Cut those corners back to keep the pitch, runoff and goal reservations walkable.
    struct Bounds {
        glm::vec2 low;
        glm::vec2 high;
    };
    constexpr float walkerMargin = 0.35f;
    const auto halfPitch = layout.pitch.size * 0.5f;
    const std::array<glm::vec2, 2> clearHalfSizes{{
        halfPitch + glm::vec2{0.0f, layout.sidelineClearance} + glm::vec2{walkerMargin},
        {halfPitch.x + layout.goalClearance.x + walkerMargin,
         layout.goalClearance.y * 0.5f + walkerMargin},
    }};
    std::vector<Bounds> boxes{{low, high}};
    for (const auto halfSize : clearHalfSizes) {
        const auto clearLow = layout.pitch.center - halfSize;
        const auto clearHigh = layout.pitch.center + halfSize;
        std::vector<Bounds> remainder;
        const auto add = [&](glm::vec2 lo, glm::vec2 hi) {
            if (lo.x < hi.x && lo.y < hi.y) remainder.push_back({lo, hi});
        };
        for (const auto& box : boxes) {
            const auto cutLow = glm::max(box.low, clearLow);
            const auto cutHigh = glm::min(box.high, clearHigh);
            if (cutLow.x >= cutHigh.x || cutLow.y >= cutHigh.y) {
                remainder.push_back(box);
                continue;
            }
            add(box.low, {cutLow.x, box.high.y});
            add({cutHigh.x, box.low.y}, box.high);
            add({cutLow.x, box.low.y}, {cutHigh.x, cutLow.y});
            add({cutLow.x, cutHigh.y}, {cutHigh.x, box.high.y});
        }
        boxes.swap(remainder);
    }
    const auto origin = layout.stadiumCenter;
    for (const auto& box : boxes) {
        ctx.addCollider({origin.x + box.low.x, 0.0f, origin.z + box.low.y},
                        {origin.x + box.high.x, height, origin.z + box.high.y});
    }
}

glm::vec3 seatColor(int tier, int row) {
    constexpr glm::vec3 red{0.70f, 0.035f, 0.09f};
    constexpr glm::vec3 darkRed{0.48f, 0.025f, 0.07f};
    const bool whiteBand = seatPattern == SeatPattern::WhiteBands && tier == 1 && row == 1;
    return whiteBand ? palette::facadeWhite : (row == 0 ? darkRed : red);
}

void buildSeatStrip(SeatStrip& strip, RowSpan span, glm::vec2 radii, glm::vec3 origin, float segmentLength) {
    constexpr float frontOffset = -0.22f;
    constexpr float topOffset = 0.22f;
    constexpr float backrestHeight = 0.35f;
    const auto backRadii = radii + glm::vec2{topOffset};
    const float sweep = span.end - span.start;
    const float width = sweep * (radii.x + radii.y) * .5f;
    const float repeats = std::max(1.0f, std::round(width / .62f));
    const auto speed = [&](float angle) {
        const auto p = ovalPoint({1,1},angle);
        return glm::length(glm::vec2{-backRadii.x*p.y,backRadii.y*p.x});
    };
    const float maxStep = segmentLength / std::min(backRadii.x,backRadii.y);
    for (float angle = span.start;;) {
        const auto axis = ovalPoint({1.0f, 1.0f}, angle);
        const auto vertex = [&](float offset, float y) {
            const auto p = (radii + glm::vec2{offset}) * axis;
            return glm::vec3{p.x - origin.x, y, p.y - origin.z};
        };
        const glm::vec3 rise{(topOffset - panBackOffset) * axis.x, backrestHeight,
                             (topOffset - panBackOffset) * axis.y};
        const auto backNormal = [&](float offset) {
            const auto edgeRadii = radii + glm::vec2{offset};
            const glm::vec3 tangent{-edgeRadii.x * axis.y, 0.0f, edgeRadii.y * axis.x};
            return glm::normalize(glm::cross(tangent, rise));
        };
        strip.push_back({repeats * (angle-span.start)/sweep, vertex(frontOffset, 0.0f), vertex(panBackOffset, 0.0f),
                         vertex(topOffset, backrestHeight), backNormal(panBackOffset),
                         backNormal(topOffset)});
        if (angle == span.end) break;
        // Speed is monotone over each quadrant, so either endpoint bounds
        // the arc traveled by the next segment.
        const float bound = std::min(span.end,angle+maxStep);
        angle = std::min(span.end,angle+segmentLength/std::max(speed(angle),speed(bound)));
    }
}

void drawSeatStrips(const SeatingRow& row, bool coarse, GLuint seatMask) {
    if (showingNormals()) {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);
        glColor3f(0.30f, 0.95f, 1.0f);
        glBegin(GL_LINES);
        for (const auto& span : row.spans) {
            const auto& strip = coarse ? span.coarse : span.fine;
            for (const auto& sample : strip) {
                drawNormal(sample.front, panNormal);
                drawNormal(sample.hinge, panNormal);
                drawNormal(sample.hinge, sample.hingeNormal);
                drawNormal(sample.top, sample.topNormal);
            }
        }
        glEnd();
        glPopAttrib();
        return;
    }

    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT);
    if (seatMask != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, seatMask);
        glEnable(GL_ALPHA_TEST);
        glAlphaFunc(GL_GREATER, .48f);
    }
    glColor3fv(&row.seatColor.x);
    for (const auto& span : row.spans) {
        const auto& strip = coarse ? span.coarse : span.fine;
        if (strip.empty()) continue;
        glBegin(GL_QUAD_STRIP);
        glNormal3fv(&panNormal.x);
        for (const auto& sample : strip) {
            glTexCoord2f(sample.u, 0.5f);
            glVertex3fv(&sample.hinge.x);
            glTexCoord2f(sample.u, 0.0f);
            glVertex3fv(&sample.front.x);
        }
        glEnd();
        glBegin(GL_QUAD_STRIP);
        for (const auto& sample : strip) {
            glTexCoord2f(sample.u, 1.0f);
            glNormal3fv(&sample.topNormal.x);
            glVertex3fv(&sample.top.x);
            glTexCoord2f(sample.u, 0.5f);
            glNormal3fv(&sample.hingeNormal.x);
            glVertex3fv(&sample.hinge.x);
        }
        glEnd();
    }
    glPopAttrib();
}

void addSpectators(std::array<Mesh, 8>& spectators, RowSpan span, glm::vec2 radii, float height,
                   std::mt19937& random) {
    constexpr float spacing = 22.0f;
    const int count = static_cast<int>(std::round((span.end - span.start) *
                                                  (radii.x + radii.y) * 0.5f / spacing));
    for (int i = 0; i < count; ++i) {
        const float jitter = std::uniform_real_distribution<float>(-0.32f, 0.32f)(random);
        const float angle = glm::mix(span.start, span.end, (i + 0.5f + jitter) / count);
        const auto point = ovalPoint(radii + glm::vec2{0.05f}, angle);
        const auto horizontal = glm::normalize(glm::vec2{-std::sin(angle) * radii.x,
                                                        std::cos(angle) * radii.y});
        const float scale = std::uniform_real_distribution<float>(0.83f, 1.10f)(random);
        const glm::vec2 inward{-horizontal.y,horizontal.x};
        const auto vertex = [&](float x, float y, float depth) {
            const auto p = point + (horizontal*x+inward*depth)*scale;
            return glm::vec3{p.x, height + y * scale, p.y};
        };
        auto& shirt = spectators[std::uniform_int_distribution<int>(0, 4)(random)];
        auto& head = spectators[std::uniform_int_distribution<int>(5, 7)(random)];
        const auto waistL = vertex(-.16f,.04f,.095f), waistR = vertex(.16f,.04f,.095f);
        const auto shoulderL = vertex(-.23f,.43f,.08f), shoulderR = vertex(.23f,.43f,.08f);
        const auto rear = vertex(0,.34f,-.155f);
        addQuad(shirt,waistL,waistR,shoulderR,shoulderL);
        addTriangle(shirt,waistL,shoulderL,rear);
        addTriangle(shirt,shoulderL,shoulderR,rear);
        addTriangle(shirt,shoulderR,waistR,rear);
        std::array<glm::vec3,4> base{vertex(-.09f,.41f,.07f),vertex(.09f,.41f,.07f),
                                    vertex(.09f,.41f,-.12f),vertex(-.09f,.41f,-.12f)};
        const auto up = glm::vec3{0,.22f*scale,0};
        for (int i=0;i<4;++i) {
            const int next = (i+1)%4;
            addQuad(head,base[i],base[next],base[next]+up,base[i]+up);
        }
        addQuad(head,base[0]+up,base[1]+up,base[2]+up,base[3]+up);
    }
}

void buildRow(SeatingRow& row, const StadiumLayout& layout, const SeatingSection& section,
              int rowIndex, int sector, citylab::Context& ctx,
              std::array<Mesh, 8>& spectators, std::mt19937& random) {
    const auto& tier = layout.tiers[section.tier];
    const auto radii = tier.firstRowRadii + glm::vec2{rowIndex * tier.rowDepth};
    const float height = tier.firstRowHeight + rowIndex * tier.risePerRow;
    const float tread = height - seatHeight;
    const auto center = ovalPoint(radii, (sector + 0.5f) * glm::half_pi<float>());
    const glm::vec3 origin{center.x, height, center.y};
    row.origin = origin - section.origin;
    row.seatColor = seatColor(section.tier, rowIndex);

    const auto inner = radii - glm::vec2{tier.rowDepth * 0.5f};
    const auto outer = radii + glm::vec2{tier.rowDepth * 0.5f};
    const auto spans = seatingSpans(layout, sector, radii, tier.rowDepth);
    for (std::size_t spanIndex = 0; spanIndex < spans.size(); ++spanIndex) {
        const auto span = spans[spanIndex];
        if (span.end <= span.start) continue;
        auto& seats = row.spans[spanIndex];
        buildSeatStrip(seats.fine, span, radii, origin, 3.0f);
        buildSeatStrip(seats.coarse, span, radii, origin, 6.0f);
        addSpectators(spectators, span, radii, height, random);
        const int segments = static_cast<int>(std::ceil((span.end - span.start) / (section.tier == 0 ? maxTreadSliceAngle : 0.22f)));
        const auto angle = [&](int i) { return span.start + (span.end - span.start) * i / segments; };
        const auto outlineOf = [&](int first, int last) -> std::array<glm::vec2, 4> {
            const float a = angle(first), b = angle(last);
            return {ovalPoint(outer, a), ovalPoint(inner, a), ovalPoint(inner, b), ovalPoint(outer, b)};
        };
        const auto concourseClearance = layout.outerSize * 0.5f + glm::vec2{2.55f};
        for (int i = 0; i < segments; ++i) {
            const auto outline = outlineOf(i, i + 1);
            if (i % 2 == 0) {
                const int end = std::min(i + 2, segments);
                const auto merged = outlineOf(i, end);
                glm::vec2 farthest{0.0f};
                for (const auto point : merged) farthest = glm::max(farthest, glm::abs(point));
                const auto extent = farthest / concourseClearance;
                // A wide axis-aligned pair can protrude through the shell into the walkway.
                if (end == i + 2 && glm::dot(extent, extent) > 1.0f) {
                    registerTread(ctx, layout, outline, tread);
                    registerTread(ctx, layout, outlineOf(i + 1, end), tread);
                } else {
                    registerTread(ctx, layout, merged, tread);
                }
            }
            const auto vertex = [&](int corner, float y) {
                const auto p = outline[corner];
                return glm::vec3{p.x, y, p.y} - origin;
            };
            addQuad(row.tread, vertex(0, tread), vertex(1, tread), vertex(2, tread), vertex(3, tread));
            addQuad(row.tread, vertex(1, tread), vertex(1, 0.0f), vertex(2, 0.0f), vertex(2, tread));
            if (rowIndex == tier.rows - 1) {
                addQuad(row.tread, vertex(3, tread), vertex(3, 0.0f), vertex(0, 0.0f), vertex(0, tread));
            }
            if (i == 0) {
                addQuad(row.tread, vertex(0, tread), vertex(0, 0.0f), vertex(1, 0.0f), vertex(1, tread));
            }
            if (i == segments - 1) {
                addQuad(row.tread, vertex(2, tread), vertex(2, 0.0f), vertex(3, 0.0f), vertex(3, tread));
            }
        }
    }
}
// The stair takes one side of the 4 m aisle, leaving a continuous ground-level lane.
void buildStairs(SeatingBowl& bowl, const StadiumLayout& layout, citylab::Context& ctx) {
    constexpr float stairSide = 0.25f;
    constexpr float firstDistance = -1.25f;
    const auto inner = layout.innerSize * 0.5f;
    for (int aisle = 0; aisle < seatingSectors; ++aisle) {
        const auto corridor = layout.spectatorCorridors[aisle].size;
        const float stairOuterEdge = std::min(corridor.x, corridor.y) * 0.5f + stairOverlap;
        const float angle = aisle * glm::half_pi<float>();
        const glm::vec2 outward{std::round(std::cos(angle)), std::round(std::sin(angle))};
        const glm::vec2 across{-outward.y, outward.x};
        const auto foot = ovalPoint(inner, angle);
        const auto point = [&](float depth, float side) {
            return foot + outward * depth + across * side;
        };
        const auto railPoint = [&](float depth, float y, float side) {
            const auto p = point(depth, side);
            return glm::vec3{p.x, y, p.y};
        };
        float start = firstDistance;
        float base = 0.0f;
        for (const auto& tier : layout.tiers) {
            for (int row = 0; row < tier.rows; ++row) {
                const float landing = tier.firstRowRadii.x - inner.x + (row + 0.5f) * tier.rowDepth;
                const float height = tier.firstRowHeight + row * tier.risePerRow - seatHeight;
                constexpr float maxRiser = 0.30f;
                const int count = static_cast<int>(std::ceil((height - base) / maxRiser));
                const float run = (landing - start) / count;
                const float rise = (height - base) / count;
                for (int step = 0; step < count; ++step) {
                    const float a = start + run * step, b = a + run;
                    const float top = base + rise * (step + 1);
                    const std::array<glm::vec2, 4> outline{
                        point(a, stairSide), point(a, stairOuterEdge),
                        point(b, stairOuterEdge), point(b, stairSide)};
                    const auto v = [&](int i, float y) { return glm::vec3{outline[i].x, y, outline[i].y}; };
                    const float previous = top - rise;
                    addQuad(bowl.stairs, v(0,top), v(1,top), v(2,top), v(3,top));
                    addQuad(bowl.stairs, v(0,previous), v(1,previous), v(1,top), v(0,top));
                    addQuad(bowl.stairs, v(3,0), v(0,0), v(0,top), v(3,top));
                    addQuad(bowl.stairs, v(1,0), v(2,0), v(2,top), v(1,top));
                    registerTread(ctx, layout, outline, top);
                }
                addQuad(bowl.rails, railPoint(start, base + 0.87f, stairSide),
                        railPoint(landing, height + 0.87f, stairSide),
                        railPoint(landing, height + 0.94f, stairSide),
                        railPoint(start, base + 0.94f, stairSide));
                addQuad(bowl.rails, railPoint(landing - 0.06f, height, stairSide),
                        railPoint(landing, height, stairSide),
                        railPoint(landing, height + 0.9f, stairSide),
                        railPoint(landing - 0.06f, height + 0.9f, stairSide));
                start = landing;
                base = height;
            }
        }
    }
}

}  // namespace

SeatingBowl makeSeatingBowl(const StadiumLayout& layout, citylab::Context& ctx) {
    SeatingBowl bowl;
    std::mt19937 random{1203};
    // One repeating seat silhouette with a narrow gap and rounded corners.
    std::array<unsigned char,32*32*4> mask{};
    for (int y = 0; y < 32; ++y) {
        for (int x = 0; x < 32; ++x) {
            const int inset = 3 + std::max(0, std::abs(y-16)-12);
            const int p = (32*y+x)*4;
            mask[p] = mask[p+1] = mask[p+2] = 255;
            mask[p+3] = x >= inset && x < 32-inset ? 255 : 0;
        }
    }
    bowl.seatMask = ctx.createTexture(32,32,mask.data(),{true,true,false});

    for (int tier = 0; tier < static_cast<int>(layout.tiers.size()); ++tier) {
        for (int sector = 0; sector < seatingSectors; ++sector) {
            const auto center = ovalPoint(layout.tiers[tier].firstRowRadii,
                                          (sector + 0.5f) * glm::half_pi<float>());
            SeatingSection section{{center.x, 0.0f, center.y}, tier, {}};
            for (int row = 0; row < layout.tiers[tier].rows; ++row) {
                buildRow(section.rows.emplace_back(), layout, section, row, sector, ctx, bowl.spectators, random);
            }
            bowl.sections.push_back(std::move(section));
        }
    }
    buildStairs(bowl, layout, ctx);
    [[maybe_unused]] std::size_t vertices = 3 * (bowl.stairs.size() + bowl.rails.size());
    for (const auto& section : bowl.sections) {
        for (const auto& row : section.rows) {
            vertices += 3 * row.tread.size();
            for (const auto& span : row.spans) {
                const auto& strip = span.fine;
                // Feedback counts each of the two quads as two triangles.
                if (!strip.empty()) vertices += 12 * (strip.size() - 1);
            }
        }
    }
    for (const auto& mesh : bowl.spectators) vertices += 3 * mesh.size();
    assert(vertices <= vertexBudget::seating);
    return bowl;
}

void drawSeatingBowl(const SeatingBowl& bowl, bool coarseStrips) {
    drawMesh(bowl.stairs, palette::concrete);
    { const ScopedMaterial finish{polished}; drawMesh(bowl.rails, palette::steel); }
    glPushAttrib(GL_LINE_BIT);
    glLineWidth(2.0f);
    for (const auto& section : bowl.sections) {
        const ScopedMatrix sectionFrame;
        glTranslatef(section.origin.x, section.origin.y, section.origin.z);
        const auto treadColor = section.tier == 0 ? glm::vec3{0.38f, 0.38f, 0.40f} : glm::vec3{0.44f, 0.42f, 0.44f};
        for (const auto& row : section.rows) {
            const ScopedMatrix rowFrame;
            glTranslatef(row.origin.x, row.origin.y, row.origin.z);
            drawMesh(row.tread, treadColor);
            const ScopedMaterial seatMaterial{semiGloss};
            drawSeatStrips(row, coarseStrips, bowl.seatMask);
        }
    }
    glPopAttrib();
}

void drawSpectators(const SeatingBowl& bowl) {
    for (std::size_t i = 0; i < bowl.spectators.size(); ++i) {
        drawMesh(bowl.spectators[i], spectatorColors[i]);
    }
}

}  // namespace team12
