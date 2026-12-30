#include "Textures.h"
#include "Materials.h"
#include "Plaza.h"

#include <algorithm>
#include <cmath>
#include <array>
#include <glm/gtc/constants.hpp>
#include "Roof.h"

namespace team12 {
namespace {

using namespace plazaPalette;
constexpr int signWidth = 128;
constexpr int signHeight = 16;
constexpr int atlasHeight = 1024;
constexpr int signCount = static_cast<int>(Wayfinding::Count);
static_assert(signCount * signHeight <= atlasHeight);
constexpr std::array<std::string_view, signCount> signs{{
    "ALLIANZ ARENA", "STADIUM", "TICKETS", "FAN SHOP", "PARKING",
    "01  EUR 25", "02  EUR 25", "HOME / AWAY", "SCARVES", "FOOTBALLS",
    "CHECKOUT", "ACCESSIBLE", "PARKING ENTRY", "PARKING EXIT", "TICKETS", "FC BAYERN FAN SHOP", "OPEN 10:00-20:00", "MATCHDAY COLLECTION",
    "EUR 89", "EUR 18", "EUR 24", "TICKET VALIDATION", "PAY HERE",
    "01", "02", "03", "04", "05", "06", "07", "08", "09", "10", "11", "12"
}};

glm::vec2 portalColumn(const StadiumLayout& layout, float side) {
    return layout.entrancePortal.center + glm::vec2{side * (layout.plot.gateWidth * 0.5f + 0.5f), 0};
}

glm::vec2 waitingBench(const StadiumLayout& layout, float index) {
    return glm::vec2{-8.65f + 1.65f*index,48.65f}*(layout.outerSize.x/112.f);
}

void fixtureCollider(citylab::Context& ctx, glm::vec2 center, glm::vec2 half, float height) {
    ctx.addCollider({center.x - half.x, 0, center.y - half.y},
                    {center.x + half.x, height, center.y + half.y});
}

void translateTo(glm::vec2 point) {
    glTranslatef(point.x, 0, point.y);
}

void drawPortal(const StadiumLayout& layout, GLuint texture, const Canopy& canopy, GLuint cloth) {
    const auto& portal = layout.entrancePortal;
    for (float side : {-1.0f, 1.0f}) {
        const auto p = portalColumn(layout, side);
        drawBox({p.x,.28f,p.y}, {0.72f,.56f,.98f}, graphite);
        drawBox({p.x,4.35f,p.y}, {.42f,8.3f,.79f}, metal);
        drawBox({p.x + side*.24f,4.37f,p.y}, {.20f,8.34f,.82f}, red);
        drawBox({p.x,4.31f,p.y+.406f}, {.11f,7.44f,.042f}, white);
    }
    const ScopedMatrix frame;
    translateTo(portal.center);
    glTranslatef(0,4.35f,0);
    const float d = portal.size.y * 0.5f;
    glPushAttrib(GL_ENABLE_BIT | GL_POLYGON_BIT);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    drawTexturedMesh(canopy.cloth, deepRed, cloth);
    glPopAttrib();
    if (showingNormals()) drawSurfaceMarker(canopy.midpoint);
    drawBox({0,3.37f,d+.14f}, {8.20f,1.03f,.36f}, graphite);
    drawWayfinding(texture, Wayfinding::Arena, {0,3.37f,d+.325f}, 7.7f,.91f);
    for (float side : {-1.0f,1.0f}) {
        const float x = side*4.54f;
        drawBox({side * 5.5f, 3.69f, 0}, {.19f, .53f, portal.size.y}, metal);
        drawBox({side * 3.94f, 4.19f, d + .14f}, {.085f, .62f, .085f}, metal);
        Mesh badge, diamond;
        addQuad(badge, {x-.29f,3.37f,d+.32f}, {x,3.08f,d+.32f}, {x+.29f,3.37f,d+.32f}, {x,3.66f,d+.32f});
        addQuad(diamond, {x-.12f,3.37f,d+.32f+.01f}, {x,3.18f,d+.32f+.01f},
                {x+.12f,3.37f,d+.32f+.01f}, {x,3.56f,d+.32f+.01f});
        drawMesh(badge, white);
        drawMesh(diamond, blue);
        drawBox({side*2.7f,3.76f,0}, {3.8f,.06f,.085f}, white);
    }
}

void drawDirectory(GLuint texture, const StadiumLayout& layout) {
    const ScopedMatrix frame;
    translateTo(layout.directory);
    drawBox({0,1.44f,0},{2.54f,2.24f,.16f},graphite);
    drawBox({0,.22f,0},{2.64f,.20f,.54f},metal);
    drawBox({0,2.60f,0},{2.54f,.08f,.17f},red);
    const glm::vec2 entrance{layout.stadiumCenter.x,layout.stadiumCenter.z+layout.mainEntrance.y};
    const glm::vec2 destinations[]{entrance,layout.ticketOffice.center,layout.fanShop.center,layout.parking.center};
    constexpr Wayfinding labels[]{Wayfinding::Stadium,Wayfinding::Tickets,Wayfinding::Shop,Wayfinding::Parking};
    for (int i = 0; i < 4; ++i) {
        const float y = 2.26f-i*.52f;
        drawWayfinding(texture,labels[i],{.22f,y,.089f},1.95f,.40f);
        // Viewed from +Z, forward (-Z) is up on the directory.
        const auto d = destinations[i]-layout.directory;
        const ScopedMatrix arrow;
        glTranslatef(-.94f,y,.094f);
        glRotatef(glm::degrees(std::atan2(-d.y,d.x)),0,0,1);
        Mesh head;
        addTriangle(head,{.18f,0,0},{-.02f,.135f,0},{-.02f,-.135f,0});
        addQuad(head,{-.16f,-.045f,0},{-.02f,-.045f,0},{-.02f,.045f,0},{-.16f,.045f,0});
        drawMesh(head,white);
    }
}

}  // namespace

GLuint makeWayfinding(citylab::Context& ctx) {
    std::vector<unsigned char> pixels(signWidth * atlasHeight * 4);
    for (int i = 0; i < signCount; ++i) {
        for (int row = 1; row < signHeight-1; ++row) {
            for (int x = 1; x < signWidth-1; ++x) {
                const auto p = 4*((i*signHeight+row)*signWidth+x);
                pixels[p] = row < 3 ? 186 : 28;
                pixels[p+1] = row < 3 ? 5 : 32;
                pixels[p+2] = row < 3 ? 45 : 40;
                pixels[p+3] = 255;
            }
        }
        const int letters = static_cast<int>(signs[i].size());
        const bool directory = i >= int(Wayfinding::Stadium) && i <= int(Wayfinding::Parking);
        const int advance = directory ? 13 : std::min(10,(signWidth-8)/letters);
        const int offset = directory ? 9 : (signWidth - advance*letters+advance-5)/2;
        for (std::size_t c = 0; c < signs[i].size(); ++c) {
            const char ch = signs[i][c];
            auto glyph = stadiumGlyph(ch);
            if (ch == '/') glyph = {1,1,2,4,8,16,16};
            for (int r = 0; r < 7; ++r) {
                for (int x = 0; x < (directory ? 10 : 5); ++x) {
                    if ((glyph[r] & (16u >> (directory ? x/2 : x))) == 0) continue;
                    const auto p = 4*((i*signHeight+12-r)*signWidth+offset+advance*c+x);
                    pixels[p] = pixels[p+1] = pixels[p+2] = 248;
                }
            }
        }
    }
    // Expand the horizontal glyph pixels to preserve their proportions on wide signs.
    constexpr int horizontalScale = 4;
    std::vector<unsigned char> wide(signWidth * horizontalScale * atlasHeight * 4);
    for (int y = 0; y < atlasHeight; ++y) for (int x = 0; x < signWidth; ++x) {
        for (int i = 0; i < horizontalScale; ++i) {
            std::copy_n(pixels.data() + (y*signWidth+x)*4, 4,
                        wide.data() + (y*signWidth*horizontalScale+x*horizontalScale+i)*4);
        }
    }
    return ctx.createTexture(signWidth * horizontalScale, atlasHeight, wide.data(), {false, false, true});
}

void drawWayfinding(GLuint texture, Wayfinding label, glm::vec3 center, float width, float height) {
    if (showingNormals() || !texture) return;
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glColor3f(1,1,1);
    const float lo = (static_cast<int>(label)*signHeight+1.5f)/atlasHeight;
    const float hi = (static_cast<int>(label)*signHeight+signHeight-1.5f)/atlasHeight;
    const float l = center.x-width*.5f, r = center.x+width*.5f;
    const float b = center.y-height*.5f, t = center.y+height*.5f;
    glBegin(GL_QUADS);
    glTexCoord2f(.012f,lo); glVertex3f(l,b,center.z);
    glTexCoord2f(.988f,lo); glVertex3f(r,b,center.z);
    glTexCoord2f(.988f,hi); glVertex3f(r,t,center.z);
    glTexCoord2f(.012f,hi); glVertex3f(l,t,center.z);
    glEnd();
    glPopAttrib();
}

void drawPaving(Footprint area, float height, glm::vec3 paint) {
    if (showingNormals()) {
        drawFaceNormal({area.center.x, height, area.center.y}, {0, 1, 0});
        return;
    }
    const auto lo = area.center-area.size*.5f, hi = area.center+area.size*.5f;
    glColor3f(paint.r,paint.g,paint.b);
    glNormal3f(0,1,0);
    glBegin(GL_QUADS);
    glVertex3f(lo.x,height,lo.y); glVertex3f(lo.x,height,hi.y);
    glVertex3f(hi.x,height,hi.y); glVertex3f(hi.x,height,lo.y);
    glEnd();
}

void drawPlazaBench(GLuint wood) {
    const ScopedMaterial finish{semiGloss};
    drawBox({0,.47f,0}, {1.78f,.085f,.47f}, {.25f,.17f,.12f});
    drawBox({0,.82f,-.23f}, {1.76f,.26f,.075f}, {.30f,.20f,.13f});
    drawTexturedBox({0,.94f,-.23f}, {1.75f,.045f,.084f}, deepRed, wood, 1.6f);
    for (float side : {-1.0f,1.0f}) {
        drawBox({side*.69f,.22f,0}, {.095f,.44f,.42f}, graphite);
        drawBox({side*.69f,.62f,-.23f}, {.086f,.64f,.08f}, metal);
    }
}

void drawPlazaPlanter() {
    drawBox({0,.24f,0}, {1.08f,.48f,1.08f}, graphite);
    drawBox({0,.46f,0}, {1.14f,.10f,1.14f}, metal);
    Mesh shrub;
    const glm::vec3 tip{0,.92f,0};
    addTriangle(shrub, {-.48f,.51f,-.44f}, tip, {.48f,.51f,-.44f});
    addTriangle(shrub, {.48f,.51f,-.44f}, tip, {.48f,.51f,.44f});
    drawMesh(shrub, {.22f,.42f,.20f});
    shrub.clear();
    addTriangle(shrub, {.48f,.51f,.44f}, tip, {-.48f,.51f,.44f});
    addTriangle(shrub, {-.48f,.51f,.44f}, tip, {-.48f,.51f,-.44f});
    drawMesh(shrub, {.32f,.48f,.21f});
}

void drawPlazaBin() {
    drawBox({0,.4f,0}, {.36f,.80f,.37f}, graphite);
    drawBox({0,.80f,0}, {.41f,.10f,.40f}, metal);
    drawBox({0,.67f,.189f}, {.23f,.10f,.015f}, deepRed);
}

void registerPlaza(const StadiumLayout& layout, citylab::Context& ctx) {
    for (float side : {-1.0f, 1.0f}) {
        fixtureCollider(ctx, portalColumn(layout, side), {.37f,.49f}, 8.54f);
        fixtureCollider(ctx, waitingBench(layout, side), {.90f,.27f}, .98f);
    }
    fixtureCollider(ctx, layout.directory, {1.32f,.27f}, 2.64f);
}

void drawPlaza(const StadiumLayout& layout, GLuint texture, const Canopy& canopy, GLuint cloth, GLuint wood) {
    drawPortal(layout, texture, canopy, cloth);
    const auto path = layout.paths[0];
    const float width = path.size.x;
    const float south = path.center.y - path.size.y*.5f;
    for (float side : {-1.0f,1.0f}) {
        const float x = path.center.x + side*(width*.5f-.25f);
        drawPaving({{x,path.center.y},{.16f,path.size.y}}, .132f, metal);
        drawPaving({{x-side*.29f,path.center.y},{.12f,path.size.y}}, .133f, deepRed);
    }
    for (float z = south+.6f; z < layout.plot.depth*.5f-.18f; z += 1.15f) {
        drawPaving({{path.center.x,z},{width-.8f,.038f}}, .134f, graphite);
    }
    const auto promenade = layout.paths[1];
    for (float side : {-1.0f,1.0f}) {
        drawPaving({{promenade.center.x,promenade.center.y+side*(promenade.size.y*.5f-.2f)},
                    {promenade.size.x,.12f}}, .134f, metal);
    }
    for (float x = promenade.center.x-promenade.size.x*.5f+1; x < promenade.center.x+promenade.size.x*.5f; x += 2.2f) {
        drawPaving({{x,promenade.center.y},{.036f,promenade.size.y-.44f}}, .135f, graphite);
    }
    for (float side : {-1.0f,1.0f}) {
        const ScopedMatrix bench;
        translateTo(waitingBench(layout,side));
        glTranslatef(0,.122f,0);
        glRotatef(180,0,1,0);
        drawPlazaBench(wood);
        glTranslatef(-side*1.45f,0,0);
        drawPlazaPlanter();
    }
    {
        const ScopedMatrix bin;
        translateTo(waitingBench(layout,0));
        glTranslatef(0,.122f,0);
        drawPlazaBin();
    }
    drawDirectory(texture, layout);
}

}  // namespace team12
