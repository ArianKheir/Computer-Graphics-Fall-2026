#include "ScrantonOffice.h"

#include "Interiors.h"
#include "Surfaces.h"

namespace team07 {
namespace {
using namespace surface;
constexpr V cream{.89f, .85f, .73f}, oak{.75f, .52f, .31f}, ink{.12f, .20f, .24f};
constexpr float height = 2.73f;
constexpr float desks[] = {1.32f, 3.54f};

template <class Visit>
void partitions(Visit wall) {
    // Keep the stair landing on the west and a full-width entrance corridor on the south.
    wall(-2.7f, -.62f, .1f, 14.5f);
    wall(3.2f, 6.58f, 9.1f, .12f);
    wall(.45f, 4.77f, .11f, 1.26f);
    wall(.45f, 2.96f, .11f, .32f);
    wall(.45f, .72f, .11f, 2.32f);
    for (float z : {2.86f, 5.34f}) wall(-1.1f, z, 3.1f, .11f);
    wall(4.94f, .16f, .1f, 1.2f);
    wall(6.36f, 1.81f, 2.8f, .12f);
    wall(-1.04f, -.45f, 3.22f, .1f);
    wall(2.55f, -.45f, 1.54f, .1f);
    wall(6.17f, -.45f, 3.16f, .1f);
    wall(4.55f, -2.25f, .11f, .47f);
    wall(6.15f, -2.25f, 3.2f, .09f);
    wall(.12f, -4.07f, 5.54f, .12f);
    wall(6.01f, -4.07f, 3.48f, .12f);
}

void salesDesk(const Finishes& f, float z, float yaw) {
    const ModelMatrix desk;
    glTranslatef(2.92f, 0, z);
    glRotatef(yaw, 0, 1, 0);
    block({0, .76f, 0}, {2.62f, .075f, .86f}, oak, f.wood);
    block({0, .46f, -.39f}, {2.56f, .51f, .06f}, cream);
    for (float x : {-.65f, .65f}) {
        block({1.61f * x, .38f, 0}, {.44f, .72f, .76f}, steel);
        for (float y : {.21f, .45f, .65f}) block({1.61f * x, y, .39f}, {.19f, .024f, .03f}, ink);
        block({x, 1.05f, -.15f}, {.59f, .48f, .16f}, dark);
        drawSign(f.signs, 8, {x, 1.07f, -.065f}, .54f);
        block({x, .813f, .2f}, {.52f, .03f, .17f}, cream);
        block({x, .47f, .81f}, {.5f, .1f, .5f}, ink);
        block({x, .75f, 1.02f}, {.5f, .58f, .085f}, ink);
        block({x, .21f, .81f}, {.12f, .42f, .12f}, steel);
    }
    block({0, .885f, .1f}, {.39f, .17f, .46f}, white);
}
}  // namespace

void addScrantonColliders(citylab::Context& ctx, const glm::vec3& origin) {
    partitions([&](float x, float z, float w, float d) {
        addBlockCollider(ctx, origin, {{x, height / 2, z}, {w, height, d}});
    });
    for (float z : desks) addBlockCollider(ctx, origin, {{2.92f, .55f, z}, {2.62f, 1.1f, .86f}});
    for (const Block& b : {Block{{3.1f, .53f, 5.4f}, {2.6f, 1.06f, .55f}},
                           Block{{6.4f, .45f, 3.85f}, {1.12f, .9f, 2.9f}},
                           Block{{-1.06f, .4f, 4.1f}, {1.9f, .8f, .72f}},
                           Block{{-.65f, .48f, -3.66f}, {3.86f, .96f, .68f}},
                           Block{{2.92f, .5f, -6.08f}, {4.3f, 1, .95f}},
                           Block{{-1.42f, 1, -7.25f}, {2.1f, 2, .9f}}})
        addBlockCollider(ctx, origin, b);
}

void drawScrantonOffice(const Finishes& f) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_LIGHTING);
    horizontal(f.carpet, 2.55f, .012f, 0, 10.44f, 15.72f, {.38f, .43f, .44f}, 2.4f);
    horizontal(f.panels, 2.55f, .018f, -2.25f, 10.44f, 3.62f, cream, 1.2f);
    horizontal(f.ceiling, 2.62f, height, 0, 10.75f, 15.97f, white, 2.4f, true);
    partitions([&](float x, float z, float w, float d) {
        block({x, height / 2, z}, {w, height, d}, cream);
        block({x, .06f, z}, {w + .02f, .12f, d + .02f}, ink);
    });
    salesDesk(f, desks[0], 180);
    salesDesk(f, desks[1], 0);
    block({3.1f, .53f, 5.4f}, {2.6f, 1.06f, .55f}, oak, f.wood);
    block({3.1f, 1.09f, 5.4f}, {2.74f, .07f, .66f}, ink);
    drawName(f, 2, {3.1f, .68f, 5.68f}, 2.35f);
    drawName(f, 3, {3.1f, .38f, 5.68f}, 1.84f);
    drawName(f, 2, {.57f, 1.76f, 6.65f}, 3.36f);
    // Conference room, manager's office and a row of filing cabinets.
    block({6.4f, .41f, 3.85f}, {1.12f, .82f, 2.9f}, oak, f.wood);
    block({-1.06f, .4f, 4.1f}, {1.9f, .8f, .72f}, oak, f.wood);
    for (int i = 0; i < 3; ++i) {
        for (float x : {5.54f, 7.23f}) {
            block({x, .23f, 2.98f + i * .92f}, {.46f, .46f, .49f}, ink);
            block({x + (x < 6 ? -.2f : .2f), .72f, 2.98f + i * .92f}, {.065f, .54f, .49f}, ink);
        }
        block({-.3f - .83f * i, .65f, .07f}, {.81f, 1.3f, .72f}, steel);
        for (int j = 0; j < 4; j++) block({-.3f - .83f * i, .2f + .3f * j, .44f}, {.23f, .04f, .03f}, cream);
    }
    drawSign(f.signs, 10, {6.38f, 1.63f, 1.885f}, 1.89f);
    // Kitchen, two washrooms and the annex.
    block({-.65f, .48f, -3.66f}, {3.86f, .96f, .68f}, oak, f.wood);
    block({-.65f, .99f, -3.66f}, {3.96f, .07f, .76f}, cream);
    block({-.65f, 1.94f, -3.8f}, {3.84f, .73f, .35f}, oak, f.wood);
    for (float z : {-1.34f, -3.15f}) {
        block({7.24f, .26f, z}, {.8f, .52f, .54f}, white);
        block({7.56f, .75f, z}, {.18f, .48f, .55f}, cream);
        block({5.45f, .42f, z - .48f}, {.68f, .84f, .5f}, white);
    }
    block({2.92f, .5f, -6.08f}, {4.3f, 1, .95f}, oak, f.wood);
    for (float x : {-1.96f, -.88f}) {
        block({x, 1, -7.25f}, {1.04f, 2, .9f}, ink);
        for (int i = 0; i < 4; ++i) drawSign(f.signs, i + 16, {x, .52f + i * .36f, -6.79f}, .71f);
    }
    glPopAttrib();
}

}  // namespace team07
