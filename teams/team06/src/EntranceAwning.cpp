#include "MeshNormals.h"
#include "EntranceAwning.h"
#include "GalleryLighting.h"

#include <array>
#include <cmath>

namespace team06 {
namespace {

using Net = std::array<std::array<Vec, 4>, 4>;
// Hall-local master net. Splitting each row at u = 1/2 produces two C1 patches.
constexpr Net kCanopy{{
    {{{-4,5,15.92f}, {-1.4f,5,15.92f}, {1.4f,5,15.92f}, {4,5,15.92f}}},
    {{{-4,5,16.65f}, {-2,5.3f,16.65f}, {2,5.7f,16.65f}, {4,5,16.65f}}},
    {{{-4.4f,4.6f,17.3f}, {-2,5.65f,17.55f}, {2,5.95f,17.55f}, {4.4f,4.6f,17.3f}}},
    {{{-4.7f,4.5f,17.9f}, {-2,5.9f,18.25f}, {2,5.9f,18.25f}, {4.7f,4.5f,17.9f}}},
}};

struct Sample {
    Vec position{0};
    Vec normal{0};
};

glm::vec4 basis(float t) {
    const float s = 1 - t;
    return {s*s*s, 3*s*s*t, 3*s*t*t, t*t*t};
}

glm::vec4 derivative(float t) {
    const float s = 1 - t;
    return {-3*s*s, 3*s*s - 6*s*t, 6*s*t - 3*t*t, 3*t*t};
}

Sample evaluate(const Net& net, float u, float v) {
    const auto bu = basis(u), bv = basis(v), du = derivative(u), dv = derivative(v);
    Sample sample;
    Vec su{0}, sv{0};
    for (int j = 0; j < 4; ++j) {
        for (int i = 0; i < 4; ++i) {
            sample.position += net[j][i] * (bu[i] * bv[j]);
            su += net[j][i] * (du[i] * bv[j]);
            sv += net[j][i] * (bu[i] * dv[j]);
        }
    }
    sample.normal = glm::normalize(glm::cross(sv, su));
    return sample;
}

std::array<Net, 2> splitCanopy() {
    std::array<Net, 2> halves;
    for (int j = 0; j < 4; ++j) {
        const auto& row = kCanopy[j];
        const Vec a = (row[0] + row[1]) * 0.5f;
        const Vec b = (row[1] + row[2]) * 0.5f;
        const Vec c = (row[2] + row[3]) * 0.5f;
        const Vec d = (a + b) * 0.5f, e = (b + c) * 0.5f;
        const Vec seam = (d + e) * 0.5f;
        halves[0][j] = {row[0], a, d, seam};
        halves[1][j] = {seam, e, c, row[3]};
    }
    return halves;
}

}  // namespace

GLuint makeAwningWeave(citylab::Context& context) {
    constexpr int size = 128;
    std::array<unsigned char, size * size * 4> pixels{};
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const bool warp = (x / 8 + y / 8) % 2 == 0;
            const int thread = warp ? x % 8 : y % 8;
            const float rib = 0.81f + 0.19f * std::sin((thread + 0.5f) * 3.14159265f / 8);
            const bool selvedge = y < 5 || y >= size - 5;
            const Vec tint = (selvedge ? Vec{0.76f, 0.43f, 0.21f} :
                              warp ? Vec{0.39f, 0.60f, 0.58f} : Vec{0.24f, 0.42f, 0.40f}) * rib;
            const int index = (y * size + x) * 4;
            for (int k = 0; k < 3; ++k)
                pixels[index + k] = static_cast<unsigned char>(255 * tint[k]);
            pixels[index + 3] = 255;
        }
    }
    return context.createTexture(size, size, pixels.data(), {true, true, false});
}

void entranceAwning(GLuint weave, bool flat) {
    constexpr int steps = 12;
    const auto halves = splitCanopy();
    const Finish glazed(kCeramicHighlight, kCeramicShininess);
    glPushAttrib(GL_ENABLE_BIT | GL_POLYGON_BIT | GL_TEXTURE_BIT);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, weave);
    for (int half = 0; half < 2; ++half) {
        Sample mesh[steps + 1][steps + 1];
        for (int j = 0; j <= steps; ++j)
            for (int i = 0; i <= steps; ++i)
                mesh[j][i] = evaluate(halves[half], float(i) / steps, float(j) / steps);
        for (int side : {1, -1}) {
            color(side == 1 ? Vec{1.0f} : Vec{0.88f, 0.98f, 1.0f});
            meshBegin(GL_TRIANGLES);
            for (int j = 0; j < steps; ++j) {
                for (int i = 0; i < steps; ++i) {
                    const auto emitTriangle = [&](glm::ivec2 a, glm::ivec2 b, glm::ivec2 c) {
                        if (side < 0) std::swap(b, c);
                        const Vec p = mesh[a.y][a.x].position;
                        const Vec face = glm::normalize(glm::cross(mesh[b.y][b.x].position - p,
                                                                  mesh[c.y][c.x].position - p));
                        for (const auto& ij : {a, b, c}) {
                            const Sample& sample = mesh[ij.y][ij.x];
                            const Vec n = flat ? face : float(side) * sample.normal;
                            meshNormal(n.x, n.y, n.z);
                            glTexCoord2f(4 * (half + float(ij.x) / steps), float(ij.y) / steps);
                            meshVertex(sample.position.x, sample.position.y, sample.position.z);
                        }
                    };
                    emitTriangle({i,j}, {i,j+1}, {i+1,j+1});
                    emitTriangle({i,j}, {i+1,j+1}, {i+1,j});
                }
            }
            meshEnd();
        }
    }
    glPopAttrib();
}

void awningMidpointMarker() {
    // Independent hand calculation in the report, in the master net's coordinates.
    constexpr Vec mid{0, 5.396875f, 17.061875f};
    MatrixFrame frame;
    glTranslatef(mid.x, mid.y, mid.z);
    const Finish marker(Vec{0}, 0, {0.89f, 0.12f, 0.50f});
    color({1.0f, 0.37f, 0.74f});
    citylab::shapes::sphere(0.13f, 12, 8);
}

}  // namespace team06
