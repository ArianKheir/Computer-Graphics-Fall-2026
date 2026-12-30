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

void addScoreboardText(ScoreText& mesh, float depth, std::string_view text,
                       float center, float width, float bottom, float top) {
    const auto columns = 6 * text.size() - 1;
    const float naturalAngle = (top-bottom)*.82f / (7*30.f);
    const float pixelAngle = std::min(naturalAngle,width / columns);
    const float height = (top-bottom)*pixelAngle/naturalAngle;
    const float baseline = (top+bottom-height)*.5f;
    float cursor = center-columns*pixelAngle*.5f;
    for (const char letter : text) {
        if (letter != ' ') {
            const float left = 30.f*cursor, right = 30.f*(cursor+5*pixelAngle);
            const auto cell = glm::vec2(atlasCell(letter))*static_cast<float>(cellSize);
            mesh.push_back({{{{left,baseline,depth},{right,baseline,depth},
                              {right,baseline+height,depth},{left,baseline+height,depth}}},cell});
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

constexpr float halfScreen = 4.7f;
constexpr float faceScaleX = halfScreen / 13.8f;
constexpr float faceScaleY = .44f;

template<class Draw>
void drawScreenFaces(const StadiumRoof& roof,const Draw& draw) {
    for (int side = 0; side < 4; ++side) {
        const ScopedMatrix face;
        glRotatef(90.f*side,0,1,0);
        glTranslatef(0,roof.screenBottom-8.f*faceScaleY,halfScreen+.015f);
        glScalef(faceScaleX,faceScaleY,1);
        draw(side);
    }
}

void addScoreboard(StadiumRoof& roof, const StadiumLayout& layout, glm::vec2 opening) {
    roof.screenBottom = layout.roofHeight-9.f;
    const auto rect = [](Mesh& mesh,float a,float b,float low,float high,float depth) {
        addQuad(mesh,{a,low,depth},{b,low,depth},{b,high,depth},{a,high,depth});
    };
    rect(roof.scoreboard,-13.8f,13.8f,8.f,17.f,0);
    rect(roof.clockText,-13.25f,13.25f,8.52f,8.66f,.014f);
    rect(roof.goalStrip,-13.25f,13.25f,8.67f,10.37f,.017f);
    for (float y : {8.05f,16.79f}) rect(roof.scoreboardBezel,-13.74f,13.74f,y,y+.16f,.02f);
    for (float x : {-13.74f,13.56f}) rect(roof.scoreboardBezel,x,x+.18f,8.21f,16.79f,.02f);
    rect(roof.scoreboardCrests[0],-12.65f,-11.95f,13.95f,14.93f,.023f);
    rect(roof.scoreboardCrests[1],11.95f,12.28f,13.95f,14.93f,.023f);
    rect(roof.scoreboardCrests[2],12.28f,12.65f,13.95f,14.93f,.023f);
    rect(roof.jersey,-1.30f,1.30f,5.02f,7.58f,.035f);
    for (float sign : {-1.f,1.f}) {
        const auto outer = [sign](float x,float y) { return glm::vec3{sign*x,y,.035f}; };
        if (sign > 0) addQuad(roof.jersey,outer(1.3f,6.42f),outer(2.02f,6.67f),
                              outer(1.82f,7.27f),outer(1.3f,7.58f));
        else addQuad(roof.jersey,outer(2.02f,6.67f),outer(1.3f,6.42f),
                     outer(1.3f,7.58f),outer(1.82f,7.27f));
    }
    for (float x : {-1.0f,1.0f}) rect(roof.jersey,x-.018f,x+.018f,7.57f,8.02f,.034f);
    addScoreboardText(roof.jerseyNumber,.052f,"5",0,.080f,5.25f,7.30f);
    addScoreboardText(roof.teamNames,.03f,homeName,-.273f,.31f,12.95f,15.95f);
    addScoreboardText(roof.teamNames,.03f,awayName,.273f,.31f,12.95f,15.95f);
    addScoreboardText(roof.timer,.03f,"90:00",0,.32f,10.75f,12.47f);
    for (int i = 0; i < 4; ++i) {
        const auto p = ovalPoint({1,1},(i+.5f)*glm::half_pi<float>());
        const auto anchor = aperturePoint(opening, std::atan2(p.y,p.x));
        roof.roofCables.push_back({p.x*5.8f,roof.screenBottom+8.9f*faceScaleY,p.y*5.8f});
        roof.roofCables.push_back({anchor.x,layout.roofHeight-.91f,anchor.y});
    }
}

void buildRigging(StadiumRoof& roof,const StadiumLayout& layout,glm::vec2 opening) {
    constexpr int slices = 48;
    const auto edge = [&](float angle,float inset,float height) {
        const auto p = aperturePoint(opening+glm::vec2{inset},angle);
        return glm::vec3{p.x,height,p.y};
    };
    for (int index = 0; index < slices; ++index) {
        const float a = glm::two_pi<float>()*index/slices;
        const float b = glm::two_pi<float>()*(index+1)/slices;
        const float ringY = layout.roofHeight-.84f;
        addQuad(roof.openingRing,edge(b,-.08f,ringY),edge(a,-.08f,ringY),
                edge(a,.31f,ringY+.06f),edge(b,.31f,ringY+.06f));
        if (index % 2 == 0) {
            const auto start = ovalPoint(layout.outerSize*.5f-glm::vec2{.60f},a);
            const auto near = edge(a,.12f,ringY-.055f);
            const auto far = glm::vec3{start.x,layout.shellSpringHeight-.15f,start.y};
            const auto along = glm::normalize(glm::vec3{-std::sin(a),0,std::cos(a)})*.12f;
            const glm::vec3 down{0,-.17f,0};
            addQuad(roof.ribs,near+along,far+along,far-along,near-along);
            addQuad(roof.ribs,near+along,near+along+down,far+along+down,far+along);
            addQuad(roof.ribs,far-along,far-along+down,near-along+down,near-along);
            addQuad(roof.ribs,near-along+down,far-along+down,far+along+down,near+along+down);
        }
    }
    const auto floodlight = pitchFloodlightPosition(layout);
    for (float end : {-1.f,1.f}) for (float x : {-14.f,0.f,14.f}) {
        const glm::vec3 center{x,floodlight.y+.64f,end*(std::abs(floodlight.z)-.48f)};
        roof.lightBars.push_back(center);
        for (float hook : {-1.32f,1.32f}) {
            const auto p = center+glm::vec3{hook,.12f,0};
            roof.roofCables.push_back(p);
            roof.roofCables.push_back(p+glm::vec3{0,layout.roofHeight-center.y-.59f,end*2.7f});
        }
        for (int row = 0; row < 2; ++row) for (int lamp = 0; lamp < 5; ++lamp) {
            const auto bulb = center+glm::vec3{(lamp-2)*.61f,-.086f,(row-.5f)*.225f};
            constexpr glm::vec3 dx{.113f,0,0}, dz{0,0,.084f};
            addQuad(roof.floodlightLenses,bulb-dx-dz,bulb+dx-dz,bulb+dx+dz,bulb-dx+dz);
        }
    }
    for (int index = 0; index < 8; ++index) {
        const float angle = (index+.5f)*glm::two_pi<float>()/8;
        const auto p = edge(angle,.58f,layout.roofHeight-1.65f);
        roof.speakers.push_back(p);
        roof.roofCables.push_back(p+glm::vec3{0,.32f,0});
        roof.roofCables.push_back(p+glm::vec3{0,1.05f,0});
    }
}

void drawScoreboardFace(const StadiumRoof& roof,int side) {
    drawMesh(roof.scoreboard, {0.025f, 0.035f, 0.052f});
    {
        const ScopedMaterial finish{semiGloss};
        drawMesh(roof.scoreboardBezel,{.47f,.53f,.60f});
    }
    drawMesh(roof.scoreboardCrests[0],{.78f,.045f,.12f});
    drawMesh(roof.scoreboardCrests[1],{.06f,.17f,.46f});
    drawMesh(roof.scoreboardCrests[2],{.48f,.035f,.16f});
    if (side % 2 == 0) {
        glPushAttrib(GL_ENABLE_BIT | GL_POLYGON_BIT | GL_CURRENT_BIT);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        drawMesh(roof.jersey,{.73f,.045f,.095f});
        if (!showingNormals()) {
            glDisable(GL_LIGHTING);
            drawScoreText(roof.scoreFont,roof.jerseyNumber,{.95f,.95f,.92f});
        }
        glPopAttrib();
    }
    if (showingNormals()) return;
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
    addScoreboardText(score,.035f,text,0,.19f,12.95f,15.95f);
    if (celebration.scorer() != Scorer::None) {
        const auto scorer = celebration.scorer() == Scorer::Bayern ? homeName : awayName;
        const auto message = "GOAL! " + std::string(scorer);
        addScoreboardText(announcement,.044f,
                          message,0,.80f,8.86f,10.14f);
    }
}

void updateScoreClock(StadiumRoof& roof, int seconds) {
    const int minutes = 88 + seconds / 60;
    seconds %= 60;
    const char clock[]{char('0' + minutes/10), char('0' + minutes%10), ':',
                       char('0' + seconds/10), char('0' + seconds%10), '\0'};
    roof.timer.clear();
    addScoreboardText(roof.timer,.035f,clock,0,.32f,10.75f,12.47f);
}

void drawScoreboardContent(const StadiumRoof& roof, const ScoreText& score, const ScoreText& announcement, bool active) {
    if (showingNormals()) return;
    drawScreenFaces(roof,[&](int) {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);
        drawScoreText(roof.scoreFont,score,{.94f,.97f,1.0f});
        drawScoreText(roof.scoreFont,roof.timer,{1.0f,.69f,.24f});
        if (active) {
            drawMesh(roof.goalStrip,{.52f,.028f,.105f});
            drawScoreText(roof.scoreFont,announcement,{1.0f,.97f,.92f});
        }
        glPopAttrib();
    });
}

StadiumRoof makeStadiumRoof(const StadiumLayout& layout, citylab::Context& ctx, GLuint membraneTexture) {
    StadiumRoof roof;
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
    for (int i = 0; i < supportCount; ++i) {
        const float angle = (i + 0.5f) * fullTurn / supportCount;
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
    }
    buildRigging(roof,layout,opening);
    roof.canopyHinge = {layout.mainEntrance.x,4.8f,layout.mainEntrance.y-.4f};
    addScoreboard(roof,layout,opening);
    return roof;
}

namespace {

void drawOpenSupport(glm::vec3 size, glm::vec3 color) {
    const auto h = size*.5f;
    const std::array<glm::vec3,4> lower{{{-h.x,-h.y,h.z},{h.x,-h.y,h.z},
                                        {h.x,-h.y,-h.z},{-h.x,-h.y,-h.z}}};
    const glm::vec3 up{0,size.y,0};
    Mesh sides;
    for (std::size_t i = 0; i < lower.size(); ++i) {
        const auto next = (i+1)%lower.size();
        addQuad(sides,lower[i],lower[next],lower[next]+up,lower[i]+up);
    }
    drawMesh(sides,color);
}

}  // namespace

void drawStadiumRoof(const StadiumRoof& roof) {
    drawTexturedMesh(roof.membrane, {0.78f, 0.80f, 0.83f}, roof.membraneTexture);
    drawTexturedMesh(roof.liner, {0.88f, 0.91f, 0.93f}, roof.membraneTexture);
    drawMesh(roof.fascia, palette::steel);
    drawMesh(roof.ribs,{.63f,.033f,.075f});
    drawMesh(roof.openingRing,{.72f,.043f,.090f});
    drawSteelLines(roof.roofCables,{.35f,.38f,.43f});
    for (const auto center : roof.lightBars) drawBox(center,{3.42f,.17f,.49f},{.16f,.20f,.24f});
    for (const auto center : roof.speakers) drawBox(center,{.40f,.65f,.38f},{.055f,.065f,.082f});
    drawBox({0,roof.screenBottom+4.5f*faceScaleY,0},
            {2*halfScreen,9.f*faceScaleY,2*halfScreen},{.084f,.095f,.124f});
    for (const auto& support : roof.supports) {
        const auto top = support.columnTop;
        {
            const ScopedMatrix column;
            glTranslatef(top.x,top.y*.5f,top.z);
            drawOpenSupport({.22f,top.y,.22f},palette::concrete);
        }
        const ScopedMatrix beam;
        const auto center = support.beamCenter;
        glTranslatef(center.x, center.y, center.z);
        glRotatef(support.yaw, 0.0f, 1.0f, 0.0f);
        glRotatef(support.pitch, 1.0f, 0.0f, 0.0f);
        glRotatef(90.f,1,0,0);
        drawOpenSupport({.30f,support.beamLength,.34f},palette::steel);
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
    floodlightLenses_.compile([&] { drawMesh(roof.floodlightLenses,{.76f,.81f,.86f}); });
    scoreboard_.compile([&] { drawScreenFaces(roof,[&](int side) { drawScoreboardFace(roof,side); }); });
}

void RoofSignLists::draw(const StadiumRoof& roof, float nightLight) const {
    {
        const ScopedMaterial glow{emissive, glm::vec3{.70f,.88f,1.f}*nightLight};
        floodlightLenses_.draw([&] { drawMesh(roof.floodlightLenses,{.76f,.81f,.86f}); });
    }
    scoreboard_.draw([&] { drawScreenFaces(roof,[&](int side) { drawScoreboardFace(roof,side); }); });
}

}  // namespace team12
