#pragma once

#include "Geometry.h"

namespace team12 {

inline constexpr int seatingSectors = 4;
inline constexpr float seatHeight = 0.42f;
inline constexpr float stairOverlap = 0.05f;

struct RowSpan {
    float start;
    float end;
};

using RowSpans = std::array<RowSpan, 2>;
RowSpans seatingSpans(const StadiumLayout& layout, int sector, glm::vec2 radii, float depth);

enum class SeatPattern { WhiteBands, SolidRed };
inline constexpr SeatPattern seatPattern = SeatPattern::WhiteBands;

struct SeatStripSample {
    float u;
    glm::vec3 front;
    glm::vec3 hinge;
    glm::vec3 top;
    glm::vec3 hingeNormal;
    glm::vec3 topNormal;
};

using SeatStrip = std::vector<SeatStripSample>;

struct SeatingSpan {
    SeatStrip fine;
    SeatStrip coarse;
};

struct SeatingRow {
    glm::vec3 origin;
    Mesh tread;
    glm::vec3 seatColor;
    std::array<SeatingSpan, std::tuple_size_v<RowSpans>> spans;
};

struct SeatingSection {
    glm::vec3 origin;
    int tier;
    std::vector<SeatingRow> rows;
};

struct SeatingBowl {
    std::vector<SeatingSection> sections;
    Mesh stairs;
    Mesh rails;
    std::array<Mesh, 8> spectators;
    GLuint seatMask = 0;
};

SeatingBowl makeSeatingBowl(const StadiumLayout& layout, citylab::Context& ctx);
void drawSpectators(const SeatingBowl& bowl);
void drawSeatingBowl(const SeatingBowl& bowl, bool coarseStrips);

}  // namespace team12
