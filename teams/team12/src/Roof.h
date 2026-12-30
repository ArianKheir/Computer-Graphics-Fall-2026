#pragma once

#include "Geometry.h"
#include "Celebration.h"

namespace team12 {

std::array<unsigned, 7> stadiumGlyph(char letter);

struct RoofSupport {
    glm::vec3 columnTop;
    glm::vec3 beamCenter;
    float beamLength;
    float yaw;
    float pitch;
};

struct ScoreGlyph {
    std::array<glm::vec3,4> corners;
    glm::vec2 atlasCell;
};

using ScoreText = std::vector<ScoreGlyph>;

struct StadiumRoof {
    Mesh membrane;
    Mesh fascia;
    Mesh liner;
    Mesh banners;
    Mesh lettering;
    Mesh bannerWords;
    GLuint advertAtlas = 0;
    GLuint membraneTexture = 0;
    Mesh scoreboard;
    Mesh scoreboardBezel;
    std::array<Mesh,3> scoreboardCrests;
    glm::vec2 scoreboardPrint;
    Mesh clockText;
    ScoreText teamNames;
    ScoreText timer;
    GLuint scoreFont = 0;
    Mesh goalStrip;
    Mesh trusses;
    Mesh roofRing;
    Mesh lampHousings;
    Mesh floodlightMasts;
    std::vector<glm::vec3> mastStays;
    Mesh floodlightLenses;
    Mesh lampFaces;
    std::array<glm::vec3, 6> bannerFixtures;
    std::vector<RoofSupport> supports;
    glm::vec3 canopyHinge;
};

StadiumRoof makeStadiumRoof(const StadiumLayout& layout, citylab::Context& ctx,
                           GLuint advertAtlas = 0, GLuint membraneTexture = 0);
void drawStadiumRoof(const StadiumRoof& roof);
void updateScoreboard(const StadiumRoof& roof, const StadiumCelebration& celebration,
                      ScoreText& score, ScoreText& announcement);
void updateScoreClock(StadiumRoof& roof, int seconds);
void drawScoreboardContent(const StadiumRoof& roof, const ScoreText& score, const ScoreText& announcement, bool active);

class RoofSignLists {
public:
    void compile(const StadiumRoof& roof);
    void draw(const StadiumRoof& roof, float nightLight, const StadiumCelebration& celebration) const;

private:
    DisplayList fixtures_;
    DisplayList lampFaces_;
    DisplayList floodlightLenses_;
    DisplayList banners_;
    DisplayList lettering_;
    DisplayList scoreboard_;
};

}  // namespace team12
