#include "Textures.h"
#include "Lighting.h"
#include "Materials.h"
#include "Roof.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <string_view>
#include <glm/gtc/constants.hpp>

namespace team12 {
namespace {

glm::vec2 aperturePoint(glm::vec2 radii, float angle) {
    const glm::vec2 direction{std::cos(angle), std::sin(angle)};
    const auto squared = direction * direction;
    return radii * direction / std::sqrt(std::sqrt(glm::dot(squared, squared)));
}

struct BannerGlyph {
    char letter;
    std::array<unsigned, 7> rows;
};

constexpr BannerGlyph glyphs[] = {
    {'A', {14,17,17,31,17,17,17}}, {'B', {30,17,17,30,17,17,30}},
    {'C', {14,17,16,16,16,17,14}}, {'E', {31,16,16,30,16,16,31}},
    {'F', {31,16,16,30,16,16,16}}, {'I', {31,4,4,4,4,4,31}},
    {'M', {17,27,21,21,17,17,17}}, {'N', {17,25,21,19,17,17,17}},
    {'R', {30,17,17,30,20,18,17}}, {'S', {15,16,16,14,1,1,30}},
    {'Y', {17,17,10,4,4,4,4}},
    {'L', {16,16,16,16,16,16,31}}, {'O', {14,17,17,17,17,17,14}},
    {'8', {14,17,17,14,17,17,14}}, {'2', {14,17,1,2,4,8,31}},
    {'9', {14,17,17,15,1,1,14}}, {'0', {14,17,17,17,17,17,14}},
    {':', {0,0,4,0,4,0,0}}, {'-', {0,0,0,31,0,0,0}},
    {'D', {30,17,17,17,17,17,30}}, {'G', {14,17,16,23,17,17,14}},
    {'H', {17,17,17,31,17,17,17}}, {'K', {17,18,20,24,20,18,17}},
    {'P', {30,17,17,30,16,16,16}}, {'T', {31,4,4,4,4,4,4}},
    {'U', {17,17,17,17,17,17,14}}, {'V', {17,17,17,17,17,10,4}},
    {'W', {17,17,17,21,21,27,17}}, {'X', {17,17,10,4,10,17,17}}, {'Z', {31,1,2,4,8,16,31}},
    {'1', {4,12,4,4,4,4,14}}, {'3', {30,1,1,14,1,1,30}},
    {'4', {2,6,10,18,31,2,2}}, {'5', {31,16,16,30,1,1,30}},
    {'6', {14,16,16,30,17,17,14}}, {'7', {31,1,2,4,8,8,8}},
    {'!', {4,4,4,4,4,0,4}},
     {'@', {10,0,17,17,17,17,14}},
};

void addWallStrip(Mesh& mesh, glm::vec2 radii, float a, float b, float low, float high) {
    const auto p = ovalPoint(radii, a);
    const auto q = ovalPoint(radii, b);
    addQuad(mesh, {p.x, low, p.y}, {q.x, low, q.y}, {q.x, high, q.y}, {p.x, high, p.y});
}

void addBanner(StadiumRoof& roof, glm::vec2 outer, float center, std::string_view words) {
    constexpr float halfAngle = 0.47f;
    constexpr int segments = 16;
    const auto fabric = outer - glm::vec2{1.54f};
    const auto print = fabric - glm::vec2{0.10f};
    for (int i = 0; i < segments; ++i) {
        const float a = center - halfAngle + 2.0f * halfAngle * i / segments;
        const float b = a + 2.0f * halfAngle / segments;
        addWallStrip(roof.banners, fabric, a, b, 8.0f, 14.1f);
        addWallStrip(roof.lettering, print, a, b, 8.30f, 8.43f);
        addWallStrip(roof.lettering, print, a, b, 13.67f, 13.80f);
    }
    const auto point = [&](float u, float y, float) {
        const auto pos = ovalPoint(print, center + u);
        return glm::vec3{pos.x, y, pos.y};
    };
    addAdvertText(roof.bannerWords, point, words, (words.size()*6-1)*.012f, 3.85f, 11.035f, 0);
}

constexpr std::string_view homeName = "FC BAYERN";
constexpr std::string_view awayName = "BARCELONA";

constexpr int cellSize = 8;
constexpr int atlasSize = 64;
constexpr int firstGlyph = 32;
constexpr int atlasColumns = atlasSize / cellSize;

glm::ivec2 atlasCell(char letter) {
    const int index = letter-firstGlyph;
    return {index % atlasColumns,index / atlasColumns};
}

GLuint makeScoreFont(citylab::Context& ctx) {
    std::array<unsigned char,atlasSize*atlasSize*4> pixels{};
    for (int letter = firstGlyph; letter < firstGlyph+atlasColumns*atlasColumns; ++letter) {
        const auto cell = atlasCell(static_cast<char>(letter))*cellSize;
        const auto rows = stadiumGlyph(static_cast<char>(letter));
        for (int y = 0; y < 7; ++y) {
            for (int x = 0; x < 5; ++x) {
                if ((rows[y] & (16u >> x)) == 0) continue;
                const int offset = 4*((cell.y+7-y)*atlasSize+cell.x+1+x);
                std::fill_n(pixels.begin()+offset,4,255);
            }
        }
    }
    return ctx.createTexture(atlasSize,atlasSize,pixels.data(),{false,false,true});
}

void addScoreboardText(ScoreText& mesh, glm::vec2 radii, std::string_view text,
                       float center, float width, float bottom, float top) {
    const auto columns = 6 * text.size() - 1;
    const float naturalAngle = (top-bottom)*.82f / (7*radii.y);
    const float pixelAngle = std::min(naturalAngle,width / columns);
    const float height = (top-bottom)*pixelAngle/naturalAngle;
    const float baseline = (top+bottom-height)*.5f;
    float cursor = center-columns*pixelAngle*.5f;
    for (const char letter : text) {
        if (letter != ' ') {
            const auto left = ovalPoint(radii,cursor);
            const auto right = ovalPoint(radii,cursor+5*pixelAngle);
            const auto cell = glm::vec2(atlasCell(letter))*static_cast<float>(cellSize);
            mesh.push_back({{{{left.x,baseline,left.y},{right.x,baseline,right.y},
                              {right.x,baseline+height,right.y},{left.x,baseline+height,left.y}}},cell});
        }
        cursor += 6*pixelAngle;
    }
}

void drawScoreText(GLuint font, const ScoreText& mesh, glm::vec3 color) {
    if (!font || mesh.empty()) return;
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER,.5f);
    glBindTexture(GL_TEXTURE_2D,font);
    glColor3f(color.r,color.g,color.b);
    glBegin(GL_QUADS);
    for (const auto& glyph : mesh) {
        constexpr glm::vec2 texels[]{{1.0f,1.0f},{6.0f,1.0f},{6.0f,8.0f},{1.0f,8.0f}};
        for (int i = 0; i < 4; ++i) {
            const auto uv = (glyph.atlasCell+texels[i])/static_cast<float>(atlasSize);
            const auto v = glyph.corners[i];
            glTexCoord2f(uv.x,uv.y);
            glVertex3f(v.x,v.y,v.z);
        }
    }
    glEnd();
    glPopAttrib();
}

void addScoreboard(StadiumRoof& roof, glm::vec2 outer) {
    const auto panel = outer - glm::vec2{1.95f};
    const auto screen = panel - glm::vec2{0.16f};
    constexpr int segments = 16;
    constexpr float halfAngle = 0.46f;
    for (int i = 0; i < segments; ++i) {
        const float a = -halfAngle + 2.0f * halfAngle * i / segments;
        const float b = a + 2.0f * halfAngle / segments;
        addWallStrip(roof.scoreboard, panel, a, b, 8.0f, 17.0f);
        addWallStrip(roof.clockText, screen, a, b, 8.45f, 8.59f);
        addWallStrip(roof.clockText, screen, a, b, 16.41f, 16.55f);
        addWallStrip(roof.goalStrip, panel - glm::vec2{.055f}, a, b, 8.67f, 10.37f);
    }
    for (int i=0; i<segments; ++i) {
        const float a=-halfAngle+2*halfAngle*i/segments, b=a+2*halfAngle/segments;
        addWallStrip(roof.scoreboardBezel,screen,a,b,8.01f,8.20f);
        addWallStrip(roof.scoreboardBezel,screen,a,b,16.78f,16.98f);
    }
    for (float edge : {-halfAngle,halfAngle}) {
        const float a = edge < 0 ? edge : edge-.008f;
        addWallStrip(roof.scoreboardBezel,screen,a,a+.008f,8.20f,16.78f);
    }
    for (int i=0;i<3;++i) {
        const float x=.368f+i*.016f;
        addWallStrip(roof.scoreboardCrests[i%2+1],screen,x,x+.014f,13.95f,14.93f);
        const float left=-.425f+i*.016f;
        addWallStrip(roof.scoreboardCrests[0],screen,left,left+.011f,13.95f,14.93f);
    }
    roof.scoreboardPrint = screen;
    addScoreboardText(roof.teamNames,screen,homeName,-.273f,.31f,12.95f,15.95f);
    addScoreboardText(roof.teamNames,screen,awayName,.273f,.31f,12.95f,15.95f);
    addScoreboardText(roof.timer,screen,"90:00",0,.32f,10.75f,12.47f);
}

void addSteelMember(Mesh& mesh, glm::vec3 a, glm::vec3 b, float width) {
    const auto axis = glm::normalize(b - a);
    const auto side = glm::normalize(glm::cross(axis, glm::vec3{0,1,0})) * width;
    const auto up = glm::cross(axis, side);
    const auto offsets = std::array<glm::vec3, 3>{-side - up * 0.55f, side - up * 0.55f, up};
    addTriangle(mesh, a + offsets[2], a + offsets[1], a + offsets[0]);
    addTriangle(mesh, b + offsets[0], b + offsets[1], b + offsets[2]);
    for (int j = 0; j < 3; ++j) {
        const int k = (j + 1) % 3;
        addQuad(mesh, a + offsets[j], a + offsets[k], b + offsets[k], b + offsets[j]);
    }
}

void addFloodlightMasts(StadiumRoof& roof, const StadiumLayout& layout) {
    const auto nearHead = pitchFloodlightPosition(layout);
    for (float end : {-1.0f, 1.0f}) {
        const glm::vec3 head{nearHead.x, nearHead.y, end * nearHead.z};
        Mesh& mast = roof.floodlightMasts;
        const glm::vec3 forward = glm::normalize(glm::vec3{layout.pitch.center.x, 0, layout.pitch.center.y} - head);
        const auto right = glm::normalize(glm::cross(glm::vec3{0, 1, 0}, forward));
        const auto up = glm::cross(forward, right);
        const auto lightBar = head - forward * 0.28f;
        const glm::vec3 anchor{0, layout.roofHeight - 0.65f, head.z + end * 3.1f};
        const glm::vec3 crown{0, layout.roofHeight + 3.2f, anchor.z - end * 0.6f};
        for (float side : {-1.0f, 1.0f}) {
            const auto foot = anchor + side * right * 1.05f;
            const auto top = crown + side * right * 0.48f;
            const auto lower = lightBar + side * right * 1.27f;
            addSteelMember(mast, foot, top, 0.15f);
            addSteelMember(mast, top, lower, 0.125f);
            addSteelMember(mast, foot, lower, 0.16f);
            addSteelMember(mast, foot, crown - side * right * 0.48f, 0.085f);
            for (float spread : {.14f,.245f}) {
                const auto p = ovalPoint(layout.innerSize*.5f+glm::vec2{2.2f},
                                         end*glm::half_pi<float>() + side*spread);
                roof.mastStays.push_back(top);
                roof.mastStays.push_back({p.x,layout.roofHeight+.018f,p.y});
            }
        }
        addSteelMember(mast, crown - right * 0.48f, crown + right * 0.48f, 0.11f);
        addSteelMember(mast, lightBar - right * 1.32f, lightBar + right * 1.32f, 0.13f);
        for (float x : {-0.82f, 0.0f, 0.82f}) {
            for (float y : {-0.29f, 0.29f}) {
                const auto lens = head + right * x + up * y;
                addSteelMember(mast, lens - forward * 0.52f, lens - forward * 0.015f, 0.35f);
                const auto rim = [&](float u, float v) { return lens + right * u + up * v; };
                addTriangle(roof.floodlightLenses, rim(-0.31f, 0.16f), rim(0, -0.30f),
                            rim(0.31f, 0.16f));
            }
        }
    }
}

void addRoofLamps(StadiumRoof& roof, glm::vec3 mount, glm::vec3 target) {
    const auto forward = glm::normalize(target - mount);
    const auto side = glm::normalize(glm::cross(glm::vec3{0,1,0}, forward));
    const auto up = glm::cross(forward, side);
    const auto center = mount + glm::vec3{0,-0.62f,0};
    addSteelMember(roof.lampHousings, mount, center - forward * 0.22f + side * 0.12f, 0.075f);
    const auto vertex = [&](float x, float y, float z) { return center + x * side + y * up + z * forward; };
    constexpr float w = 1.04f, h = 0.35f, front = 0.12f, back = -0.26f;
    const std::array<glm::vec3, 4> rim{vertex(-w,-h,front), vertex(w,-h,front),
                                      vertex(w,h,front), vertex(-w,h,front)};
    const std::array<glm::vec3, 4> rear{vertex(-w,-h,back), vertex(w,-h,back),
                                       vertex(w,h,back), vertex(-w,h,back)};
    const std::array<glm::vec3, 4> recess{vertex(-.99f,-.30f,0), vertex(.99f,-.30f,0),
                                         vertex(.99f,.30f,0), vertex(-.99f,.30f,0)};
    addQuad(roof.lampHousings, rear[3], rear[2], rear[1], rear[0]);
    for (int j = 0; j < 4; ++j) {
        const int k = (j + 1) % 4;
        addQuad(roof.lampHousings, rear[j], rear[k], rim[k], rim[j]);
        addQuad(roof.lampHousings, rim[j], rim[k], recess[k], recess[j]);
    }
    addQuad(roof.lampHousings, recess[0], recess[1], recess[2], recess[3]);
    for (float y : {-0.16f, 0.16f}) {
        for (float x : {-0.66f, 0.0f, 0.66f}) {
            addQuad(roof.lampFaces, vertex(x-.29f,y-.125f,.03f), vertex(x+.29f,y-.125f,.03f),
                    vertex(x+.29f,y+.125f,.03f), vertex(x-.29f,y+.125f,.03f));
        }
    }
}

void drawBannerFixtures(const StadiumRoof& roof) {
    for (const auto position : roof.bannerFixtures) {
        const float wallward = std::copysign(1.0f, position.z);
        drawBox(position + glm::vec3{0.0f, 0.06f, wallward * 0.94f},
                {0.14f, 0.12f, 1.95f}, palette::steel);
        drawBox(position, {0.80f, 0.26f, 0.50f}, palette::steel);
    }
}

void drawBannerLampFaces(const StadiumRoof& roof) {
    for (const auto p : roof.bannerFixtures) {
        const float y = p.y - 0.14f;
        glColor3f(0.76f, 0.68f, 0.52f);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glBegin(GL_QUADS);
        glVertex3f(p.x - 0.34f, y, p.z - 0.20f);
        glVertex3f(p.x + 0.34f, y, p.z - 0.20f);
        glVertex3f(p.x + 0.34f, y, p.z + 0.20f);
        glVertex3f(p.x - 0.34f, y, p.z + 0.20f);
        glEnd();
    }
}

constexpr glm::vec3 bannerPaint{0.54f, 0.035f, 0.10f};
constexpr glm::vec3 letteringPaint{0.97f, 0.95f, 0.92f};

void drawScoreboard(const StadiumRoof& roof) {
    drawMesh(roof.scoreboard, {0.025f, 0.035f, 0.052f});
    {
        const ScopedMaterial finish{semiGloss};
        drawMesh(roof.scoreboardBezel,{.47f,.53f,.60f});
    }
    drawMesh(roof.scoreboardCrests[0],{.78f,.045f,.12f});
    drawMesh(roof.scoreboardCrests[1],{.06f,.17f,.46f});
    drawMesh(roof.scoreboardCrests[2],{.48f,.035f,.16f});
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    drawMesh(roof.clockText,{.80f,.48f,.12f});
    drawScoreText(roof.scoreFont,roof.teamNames,{.86f,.89f,.94f});
    glPopAttrib();
}

}  // namespace

std::array<unsigned, 7> stadiumGlyph(char letter) {
    for (const auto& glyph : glyphs) {
        if (glyph.letter == letter) return glyph.rows;
    }
    return {};
}

void updateScoreboard(const StadiumRoof& roof, const StadiumCelebration& celebration,
                      ScoreText& score, ScoreText& announcement) {
    score.clear();
    announcement.clear();
    const auto text = std::to_string(celebration.bayern()) + "-" +
                      std::to_string(celebration.barcelona());
    addScoreboardText(score,roof.scoreboardPrint,text,0,.19f,12.95f,15.95f);
    if (celebration.scorer() != Scorer::None) {
        const auto scorer = celebration.scorer() == Scorer::Bayern ? homeName : awayName;
        const auto message = "GOAL! " + std::string(scorer);
        addScoreboardText(announcement,roof.scoreboardPrint- glm::vec2{.10f},
                          message,0,.80f,8.86f,10.14f);
    }
}

void updateScoreClock(StadiumRoof& roof, int seconds) {
    const int minutes = 88 + seconds / 60;
    seconds %= 60;
    const char clock[]{char('0' + minutes/10), char('0' + minutes%10), ':',
                       char('0' + seconds/10), char('0' + seconds%10), '\0'};
    roof.timer.clear();
    addScoreboardText(roof.timer,roof.scoreboardPrint,clock,0,.32f,10.75f,12.47f);
}

void drawScoreboardContent(const StadiumRoof& roof, const ScoreText& score, const ScoreText& announcement, bool active) {
    if (showingNormals()) return;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    drawScoreText(roof.scoreFont,score,{.94f,.97f,1.0f});
    drawScoreText(roof.scoreFont,roof.timer,{1.0f,.69f,.24f});
    if (active) {
        drawMesh(roof.goalStrip,{.52f,.028f,.105f});
        drawScoreText(roof.scoreFont,announcement,{1.0f,.97f,.92f});
    }
    glPopAttrib();
}

StadiumRoof makeStadiumRoof(const StadiumLayout& layout, citylab::Context& ctx, GLuint advertAtlas, GLuint membraneTexture) {
    StadiumRoof roof;
    roof.advertAtlas = advertAtlas;
    roof.membraneTexture = membraneTexture;
    roof.scoreFont = makeScoreFont(ctx);
    constexpr int roofSlices = 48;
    constexpr float fullTurn = glm::two_pi<float>();
    const auto outer = layout.outerSize * 0.5f;
    const auto inner = layout.innerSize * 0.5f;
    // A rounded rectangle shades the touchlines while retaining the pitch corners.
    const auto opening = inner * glm::vec2{41.0f / 48.0f, 25.5f / 30.0f};
    const auto highEdge = inner + glm::vec2{2.2f};
    const auto point = [](glm::vec2 radii, float angle, float y) {
        const auto p = ovalPoint(radii, angle);
        return glm::vec3{p.x, y, p.y};
    };
    const auto profile = [&](float angle) -> std::array<glm::vec3, 6> {
        const auto lip = aperturePoint(opening, angle);
        return {point(outer, angle, layout.shellSpringHeight + 0.20f),
                point(highEdge, angle, layout.roofHeight),
                {lip.x, layout.roofHeight - 0.35f, lip.y},
                {lip.x, layout.roofHeight - 0.78f, lip.y},
                point(highEdge, angle, layout.roofHeight - 0.50f),
                point(outer, angle, layout.shellSpringHeight)};
    };
    const auto first = profile(0.0f);
    auto a = first;
    for (int i = 1; i <= roofSlices; ++i) {
        const auto b = i == roofSlices ? first : profile(i * fullTurn / roofSlices);
        for (int edge = 0; edge < static_cast<int>(a.size()); ++edge) {
            const int next = (edge + 1) % static_cast<int>(a.size());
            auto& mesh = edge == 2 || edge == 5 ? roof.fascia : (edge == 1 || edge == 3 ? roof.liner : roof.membrane);
            const auto n = glm::normalize(glm::cross(a[next] - a[edge], b[edge] - a[edge]));
            const SurfaceVertex x{a[edge],n,{0,0}}, y{a[next],n,{0,1}},
                                z{b[next],n,{1,1}}, w{b[edge],n,{1,0}};
            addSmoothTriangle(mesh,x,y,z);
            addSmoothTriangle(mesh,x,z,w);
        }
        a = b;
    }

    constexpr int supportCount = 24;
    const auto ringPoint = [&](float angle) {
        const auto p = aperturePoint(opening + glm::vec2{0.90f}, angle);
        return glm::vec3{p.x, layout.roofHeight - 1.0f, p.y};
    };
    for (int i = 0; i < supportCount; ++i) {
        const float angle = (i + 0.5f) * fullTurn / supportCount;
        const auto ring = ringPoint(angle);
        addSteelMember(roof.roofRing, ring, ringPoint(angle + fullTurn / supportCount), 0.12f);
        const auto column = point(outer - glm::vec2{1.14f}, angle, layout.shellSpringHeight + 0.68f);
        const auto tunnel = layout.playerTunnel;
        if (column.x > tunnel.center.x - tunnel.size.x * 0.5f &&
            std::abs(column.z - tunnel.center.y) < tunnel.size.y * 0.5f + 0.45f) {
            continue;
        }
        const auto lip = aperturePoint(opening + glm::vec2{0.3f}, angle);
        const glm::vec3 tip{lip.x, layout.roofHeight - 0.83f, lip.y};
        const auto delta = tip - column;
        roof.supports.push_back({column, (column + tip) * 0.5f, glm::length(delta),
            glm::degrees(std::atan2(delta.x, delta.z)),
            -glm::degrees(std::atan2(delta.y, glm::length(glm::vec2{delta.x, delta.z})))});
        if (i % 2 == 0) {
            const auto lower = glm::mix(column, tip, 0.51f) - glm::vec3{0,1.45f,0};
            addSteelMember(roof.trusses, column, lower, 0.11f);
            addSteelMember(roof.trusses, lower, ring, 0.11f);
            addSteelMember(roof.trusses, lower, glm::mix(column, tip, 0.34f), 0.085f);
            addSteelMember(roof.trusses, lower, glm::mix(column, tip, 0.72f), 0.085f);
        }
        if (i % 3 == 0) {
            addRoofLamps(roof, ring, {layout.pitch.center.x, 0, layout.pitch.center.y});
        }
    }
    addFloodlightMasts(roof, layout);
    roof.canopyHinge = {layout.mainEntrance.x, 4.8f, layout.mainEntrance.y - 0.4f};
    addBanner(roof, outer, glm::half_pi<float>(), "MIA SAN MIA");
    addBanner(roof, outer, 3.0f * glm::half_pi<float>(), "FC BAYERN");
    addScoreboard(roof, outer);
    std::size_t fixtureIndex = 0;
    for (const float center : {glm::half_pi<float>(), 3.0f * glm::half_pi<float>()}) {
        for (const float offset : {-0.29f, 0.0f, 0.29f}) {
            roof.bannerFixtures[fixtureIndex++] = point(outer - glm::vec2{3.0f}, center + offset, 15.0f);
        }
    }
    for (int i = 0; i < roofSlices; ++i) {
        addWallStrip(roof.banners, outer - glm::vec2{1.48f}, i * fullTurn / roofSlices,
                     (i + 1) * fullTurn / roofSlices, 6.4f, 7.05f);
    }
    return roof;
}

void drawStadiumRoof(const StadiumRoof& roof) {
    drawTexturedMesh(roof.membrane, {0.78f, 0.80f, 0.83f}, roof.membraneTexture);
    drawTexturedMesh(roof.liner, {0.88f, 0.91f, 0.93f}, roof.membraneTexture);
    drawMesh(roof.fascia, palette::steel);
    drawMesh(roof.trusses, {0.50f, 0.54f, 0.59f});
    drawMesh(roof.roofRing, palette::steel);
    drawMesh(roof.lampHousings, {0.16f, 0.18f, 0.22f});
    drawMesh(roof.floodlightMasts, {0.35f, 0.40f, 0.46f});
    drawSteelLines(roof.mastStays,{.36f,.42f,.48f});
    for (const auto& support : roof.supports) {
        const auto top = support.columnTop;
        drawBox({top.x, top.y * 0.5f, top.z}, {0.22f, top.y, 0.22f}, palette::concrete);
        const ScopedMatrix beam;
        const auto center = support.beamCenter;
        glTranslatef(center.x, center.y, center.z);
        glRotatef(support.yaw, 0.0f, 1.0f, 0.0f);
        glRotatef(support.pitch, 1.0f, 0.0f, 0.0f);
        glScalef(0.30f, 0.34f, support.beamLength);
        drawBox({}, {1.0f, 1.0f, 1.0f}, palette::steel);
    }

    const ScopedMatrix canopy;
    const auto hinge = roof.canopyHinge;
    glTranslatef(hinge.x, hinge.y, hinge.z);  // T(p): hinge at the entrance lintel.
    glRotatef(12.0f, 1.0f, 0.0f, 0.0f);  // R: static tilt about the hinge axis.
    glTranslatef(-hinge.x, -hinge.y, -hinge.z);  // T(-p): move the hinge to the origin.
    drawBox({hinge.x, hinge.y, hinge.z + 1.3f}, {5.25f, 0.20f, 2.6f}, palette::steel);
    for (const float x : {-2.2f, 2.2f}) {
        drawBox({hinge.x + x, hinge.y - 0.17f, hinge.z + 1.3f}, {0.15f, 0.14f, 2.6f}, palette::concrete);
    }
}

void RoofSignLists::compile(const StadiumRoof& roof) {
    fixtures_.compile([&] { drawBannerFixtures(roof); });
    floodlightLenses_.compile([&] { drawMesh(roof.floodlightLenses, {0.74f, 0.80f, 0.88f}); });
    lampFaces_.compile([&] { drawBannerLampFaces(roof); });
    banners_.compile([&] { drawMesh(roof.banners, bannerPaint); });
    lettering_.compile([&] { drawMesh(roof.lettering, letteringPaint); drawAdvert(roof.bannerWords, roof.advertAtlas, letteringPaint); });
    scoreboard_.compile([&] { drawScoreboard(roof); });
}

void RoofSignLists::draw(const StadiumRoof& roof, float nightLight,
                        const StadiumCelebration& celebration) const {
    {
        const ScopedMaterial glow{emissive, glm::vec3{0.70f, 0.88f, 1.0f} * nightLight};
        floodlightLenses_.draw([&] { drawMesh(roof.floodlightLenses, {0.74f, 0.80f, 0.88f}); });
    }
    const float strength = celebration.strength();
    const float pulse = celebration.pulse();
    {
        const auto warm = glm::mix(glm::vec3{.80f,.74f,.57f},
                                   glm::mix(glm::vec3{1,.11f,.19f},glm::vec3{1},pulse),strength);
        const ScopedMaterial lamps{emissive, warm * nightLight};
        drawMesh(roof.lampFaces,{.62f,.63f,.64f});
    }
    fixtures_.draw([&] { drawBannerFixtures(roof); });
    glPushAttrib(GL_LIGHTING_BIT);
    const GLfloat lamp[]{(.84f+strength*.66f)*nightLight, (.68f+strength*pulse*.46f)*nightLight,
                         (.48f+strength*pulse*.48f)*nightLight, 1};
    {
        const ScopedMaterial glow{emissive, {lamp[0], lamp[1], lamp[2]}};
        lampFaces_.draw([&] { drawBannerLampFaces(roof); });
    }
    const GLfloat bannerGlow[]{(.18f+.46f*strength)*nightLight, (.018f+.20f*strength*pulse)*nightLight,
                               (.036f+.21f*strength*pulse)*nightLight, 1};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, bannerGlow);
    banners_.draw([&] { drawMesh(roof.banners, bannerPaint); });
    const GLfloat whiteGlow[]{0.39f * nightLight, 0.37f * nightLight, 0.33f * nightLight, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, whiteGlow);
    lettering_.draw([&] { drawMesh(roof.lettering, letteringPaint); drawAdvert(roof.bannerWords, roof.advertAtlas, letteringPaint); });
    glPopAttrib();
    scoreboard_.draw([&] { drawScoreboard(roof); });
}

}  // namespace team12
