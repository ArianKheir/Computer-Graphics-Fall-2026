#include "MeshNormals.h"
#include "CourtyardAnimation.h"
#include "GalleryLighting.h"

#include <algorithm>
#include <cmath>

namespace team06 {
namespace {

using namespace palette;

using Cubic = std::array<Vec, 4>;

// Each incoming and outgoing handle uses the same offset from its join.
// The final join at (0, 7, 38) has the same construction as the other three.
constexpr std::array<Cubic, 4> kRoute{{
    {{{0, 7, 38}, {6, 7.5f, 38}, {11, 7.5f, 32}, {11, 8, 25}}},
    {{{11, 8, 25}, {11, 8.5f, 18}, {6, 9, 12}, {0, 8.5f, 12}}},
    {{{0, 8.5f, 12}, {-6, 8, 12}, {-11, 8, 18}, {-11, 7.5f, 25}}},
    {{{-11, 7.5f, 25}, {-11, 7, 32}, {-6, 6.5f, 38}, {0, 7, 38}}},
}};
constexpr double kSculptureSpeedMetresPerSecond = 4.0;
constexpr float kSculptureRollDegrees = 18.0f;
constexpr float kTau = 6.28318530718f;
constexpr double kParticleStepSeconds = 1.0 / 120.0;
constexpr float kGravityMetresPerSecondSquared = 9.81f;
constexpr float kDragPerSecond = 0.30f;
constexpr float kMinTiltDegrees = 8.0f;
constexpr float kMaxTiltDegrees = 15.0f;
constexpr float kMinLaunchMetresPerSecond = 5.9f;
constexpr float kMaxLaunchMetresPerSecond = 7.2f;
constexpr float kMinLifetimeSeconds = 1.10f;
constexpr float kMaxLifetimeSeconds = 1.58f;
constexpr float kNozzleHeight = 0.93f;
constexpr float kWaterHeight = 0.32f;
constexpr float kStreakSeconds = 0.037f;
constexpr unsigned kFountainSeed = 406;

void vertex(const Vec& p) {
    meshVertex(p.x, p.y, p.z);
}

Vec pointOn(const Cubic& p, float u) {
    const Vec a = glm::mix(p[0], p[1], u);
    const Vec b = glm::mix(p[1], p[2], u);
    const Vec c = glm::mix(p[2], p[3], u);
    return glm::mix(glm::mix(a, b, u), glm::mix(b, c, u), u);
}

Vec tangentOn(const Cubic& p, float u) {
    const float v = 1.0f - u;
    return 3.0f * (v * v * (p[1] - p[0]) + 2.0f * v * u * (p[2] - p[1])
                    + u * u * (p[3] - p[2]));
}

Vec ribbonSpine(float t) {
    const float x = 1.78f * std::sin(t) * (1.0f + 0.14f * std::cos(t));
    const float y = 0.97f * std::sin(2.0f * t) - 0.31f * std::sin(t) + 0.11f * std::cos(3.0f * t);
    // The crossing separates in depth. The slant comes from a rigid XY rotation.
    constexpr float c = 0.7986355f;
    constexpr float s = 0.6018150f;
    return {c * x - s * y, s * x + c * y, 0.69f * std::cos(t) + 0.16f * std::sin(2.0f * t)};
}

Vec ribbonSurface(float t, float across, float face) {
    constexpr float delta = 0.001f;
    const Vec forward = glm::normalize(ribbonSpine(t + delta) - ribbonSpine(t - delta));
    const Vec flatSide = glm::normalize(glm::cross(Vec{0, 0, 1}, forward));
    const float twist = 1.18f * std::sin(t - 0.8f) + 0.40f * std::sin(2.0f * t + 0.5f) + 0.27f;
    const Vec side = std::cos(twist) * flatSide + std::sin(twist) * glm::cross(forward, flatSide);
    const Vec normal = glm::cross(forward, side);
    const float halfWidth = 0.36f + 0.10f * std::cos(2.0f * t - 0.62f) + 0.07f * std::sin(t + 0.53f);
    const float crown = 0.084f * (1.0f - across * across);
    return ribbonSpine(t) + side * (halfWidth * across) + normal * (crown + 0.037f * face);
}

void counterform() {
    constexpr int rings = 112;
    constexpr std::array<float, 6> bands{-1.0f, -0.88f, -0.69f, 0.69f, 0.88f, 1.0f};
    constexpr Vec copper{0.82f, 0.40f, 0.21f};
    constexpr Vec rose{0.52f, 0.21f, 0.14f};
    constexpr Vec polished{0.91f, 0.57f, 0.29f};
    constexpr Vec enamel{0.88f, 0.80f, 0.66f};
    constexpr Vec charcoal{0.10f, 0.13f, 0.14f};
    const auto faceVertex = [](float t, float across, float face) {
        constexpr float delta = 0.002f;
        const Vec along = ribbonSurface(t + delta, across, face) - ribbonSurface(t - delta, across, face);
        const Vec width = ribbonSurface(t, across + delta, face) - ribbonSurface(t, across - delta, face);
        const Vec n = face * glm::normalize(glm::cross(along, width));
        meshNormal(n.x, n.y, n.z);
        vertex(ribbonSurface(t, across, face));
    };

    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    const GLfloat sheen[]{0.48f, 0.35f, 0.25f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, sheen);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 38.0f);
    meshBegin(GL_QUADS);
    for (int ring = 0; ring < rings; ++ring) {
        const float t0 = kTau * ring / rings;
        const float t1 = kTau * ((ring + 1) % rings) / rings;
        const float midpoint = kTau * (ring + 0.5f) / rings;
        const float glazeMix = glm::smoothstep(-0.25f, 0.25f, -std::sin(midpoint));
        for (std::size_t band = 0; band + 1 < bands.size(); ++band) {
            const float a = bands[band];
            const float b = bands[band + 1];
            const bool edge = band == 0 || band == bands.size() - 2;
            const bool inlay = band == 1 || band == bands.size() - 3;
            color(edge ? polished : glm::mix(copper, inlay ? charcoal : enamel, glazeMix));
            faceVertex(t0, a, 1);
            faceVertex(t1, a, 1);
            faceVertex(t1, b, 1);
            faceVertex(t0, b, 1);
            color(edge ? polished : glm::mix(inlay ? charcoal : enamel, rose, glazeMix));
            faceVertex(t0, b, -1);
            faceVertex(t1, b, -1);
            faceVertex(t1, a, -1);
            faceVertex(t0, a, -1);
        }
        for (const float side : {-1.0f, 1.0f}) {
            const float face = side;
            const Vec a = ribbonSurface(t0, side, face);
            const Vec b = ribbonSurface(t1, side, face);
            const Vec c = ribbonSurface(t1, side, -face);
            const Vec d = ribbonSurface(t0, side, -face);
            const Vec n = glm::normalize(glm::cross(b - a, d - a));
            meshNormal(n.x, n.y, n.z);
            color(polished);
            vertex(a);
            vertex(b);
            vertex(c);
            vertex(d);
        }
    }
    meshEnd();
    glPopAttrib();
}

void basinProfile(GLuint mosaic) {
    // A turned ceramic lip. Average the adjacent profile tangents through
    // the bevels, but keep the underside and the inner floor separate.
    constexpr float outer = CourtyardFountain::kOuterRadius;
    constexpr std::array<glm::vec2, 11> profile{{
        {2.62f, 0.05f}, {2.76f, 0.09f}, {outer, 0.14f}, {outer, 0.36f},
        {2.78f, 0.43f}, {2.73f, 0.48f}, {2.61f, 0.48f}, {2.56f, 0.45f},
        {2.54f, 0.40f}, {2.54f, 0.19f}, {2.45f, 0.14f},
    }};
    constexpr int sides = 48;
    std::array<glm::vec2, profile.size()> normals{};
    std::array<float, profile.size()> distance{};
    for (std::size_t i = 1; i < profile.size(); ++i) {
        const auto step = profile[i] - profile[i - 1];
        distance[i] = distance[i - 1] + glm::length(step);
        const auto n = glm::normalize(glm::vec2{step.y, -step.x});
        normals[i - 1] += n;
        normals[i] += n;
    }
    for (auto& n : normals) n = glm::normalize(n);

    Finish ceramic(kCeramicHighlight, kCeramicShininess);
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, mosaic);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    color({1, 1, 1});
    const auto emit = [&](std::size_t row, int side) {
        const float u = static_cast<float>(side) / sides;
        // Reuse the exact position and normal at the seam, keeping u = 1.
        const float angle = kTau * (side % sides) / sides;
        const float c = std::cos(angle), s = std::sin(angle);
        const auto n = normals[row];
        meshNormal(n.x * c, n.y, n.x * s);
        glTexCoord2f(8 * u, distance[row] / distance.back());
        meshVertex(profile[row].x * c, profile[row].y, profile[row].x * s);
    };
    meshBegin(GL_TRIANGLES);
    for (std::size_t row = 0; row + 1 < profile.size(); ++row) {
        for (int side = 0; side < sides; ++side) {
            emit(row, side);
            emit(row + 1, side);
            emit(row + 1, side + 1);
            emit(row, side);
            emit(row + 1, side + 1);
            emit(row, side + 1);
        }
    }
    meshEnd();
    glPopAttrib();
}

}  // namespace

CourtyardSculpture::~CourtyardSculpture() {
    if (mesh_) glDeleteLists(mesh_, 1);
}

void CourtyardSculpture::init() {
    static_assert(kRoute.size() == kSegments);
    samples_[0] = {kRoute.front().front(), 0.0};
    for (int i = 1; i <= kSamples; ++i) {
        const int segment = (i - 1) / kSamplesPerSegment;
        const float u = static_cast<float>(i - segment * kSamplesPerSegment) / kSamplesPerSegment;
        const Vec position = pointOn(kRoute[segment], u);
        const auto& previous = samples_[i - 1];
        samples_[i] = {position, previous.distance + glm::length(position - previous.position)};
    }
    mesh_ = glGenLists(1);
    if (mesh_) {
        glNewList(mesh_, GL_COMPILE);
        counterform();
        glEndList();
    }
    reset();
}

void CourtyardSculpture::reset() {
    showGuide_ = false;
    setPose(0.0);
}

void CourtyardSculpture::update(double time) {
    setPose(std::fmod(kSculptureSpeedMetresPerSecond * time, samples_.back().distance));
}

void CourtyardSculpture::setPose(double distance) {
    const auto upper = std::lower_bound(samples_.begin() + 1, samples_.end(), distance,
                                       [](const PathSample& sample, double target) {
                                           return sample.distance < target;
                                       });
    const auto lower = upper - 1;
    const double fraction = (distance - lower->distance) / (upper->distance - lower->distance);
    const int lowerIndex = static_cast<int>(lower - samples_.begin());
    const int segment = lowerIndex / kSamplesPerSegment;
    const float u = static_cast<float>((lowerIndex % kSamplesPerSegment + fraction) / kSamplesPerSegment);
    position_ = pointOn(kRoute[segment], u);
    forward_ = glm::normalize(tangentOn(kRoute[segment], u));
    const float lap = static_cast<float>(distance / samples_.back().distance);
    rollDegrees_ = kSculptureRollDegrees * std::sin(kTau * lap);
}

const std::array<std::array<Vec, 4>, 56>& counterformShadowMesh() {
    static const auto panels = [] {
        std::array<std::array<Vec, 4>, 56> mesh;
        for (std::size_t i = 0; i < mesh.size(); ++i) {
            const float a = kTau * i / mesh.size();
            const float b = kTau * ((i + 1) % mesh.size()) / mesh.size();
            mesh[i] = {ribbonSurface(a, -1, 0), ribbonSurface(b, -1, 0),
                       ribbonSurface(b, 1, 0), ribbonSurface(a, 1, 0)};
        }
        return mesh;
    }();
    return panels;
}

glm::mat4 CourtyardSculpture::poseMatrix() const {
    const Vec right = glm::normalize(glm::cross(Vec{0, 1, 0}, forward_));
    const Vec up = glm::cross(forward_, right);
    const glm::mat4 orientation{glm::vec4(right, 0), glm::vec4(up, 0),
                                glm::vec4(forward_, 0), glm::vec4(position_, 1)};
    return glm::rotate(orientation, glm::radians(rollDegrees_), Vec{0, 0, 1});
}

Vec CourtyardSculpture::lampSocket() {
    static const Vec mount = ribbonSurface(4.10f, 0, -1);
    return mount + Vec{0.0f, -0.22f, 0.0f};
}

void CourtyardSculpture::draw(float lightLevel) const {
    if (showGuide_ && !drawingNormalOverlay()) drawGuide();
    MatrixFrame frame;
    const auto pose = poseMatrix();
    glMultMatrixf(&pose[0][0]);
    if (mesh_ && !drawingNormalOverlay()) glCallList(mesh_);
    else counterform();
    const Vec socket = lampSocket();
    block(socket + Vec{0, 0.12f, 0}, {0.13f, 0.25f, 0.14f}, kBasalt);
    const Finish lens(Vec{0}, 0, kMintLens * (0.008f + lightLevel * 0.88f));
    block(socket, {0.31f, 0.13f, 0.25f}, kMintLens * 0.65f);
}

void CourtyardSculpture::drawGuide() const {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    meshNormal(0, 1, 0);
    constexpr Vec handleTint{0.56f, 0.15f, 0.08f};
    glLineWidth(2.0f);
    color(handleTint);
    for (const Cubic& segment : kRoute) {
        meshBegin(GL_LINE_STRIP);
        for (const Vec& p : segment) vertex(p);
        meshEnd();
        for (const Vec& p : segment) block(p, Vec{0.20f}, handleTint);
    }
    color({0.02f, 0.62f, 0.70f});
    meshBegin(GL_LINE_STRIP);
    for (const PathSample& sample : samples_) vertex(sample.position);
    meshEnd();
    {
        MatrixFrame marker;
        const Vec midpoint = pointOn(kRoute.front(), 0.5f);
        glTranslatef(midpoint.x, midpoint.y, midpoint.z);
        color({0.98f, 0.26f, 0.78f});
        citylab::shapes::sphere(0.27f, 12, 8);
    }
    glPopAttrib();
}

void CourtyardFountain::drawBasin(GLuint mosaic) {
    MatrixFrame basin;
    glTranslatef(kCenter.x, kCenter.y, kCenter.z);
    basinProfile(mosaic);
    Finish water(kPolishedHighlight, kPolishedShininess);
    medallion(0, kWaterHeight, 0, 2.54f, {0.10f, 0.35f, 0.42f}, 48);
    for (const float radius : {0.88f, 1.43f, 2.04f}) {
        color({0.27f, 0.60f, 0.64f});
        meshNormal(0, 1, 0);
        meshBegin(GL_LINE_LOOP);
        for (int i = 0; i < 48; ++i) {
            const float angle = kTau * i / 48;
            meshVertex(radius * std::cos(angle), kWaterHeight + 0.008f, radius * std::sin(angle));
        }
        meshEnd();
    }
    block({0, 0.39f, 0}, {0.83f, 0.22f, 0.83f}, ink);
    block({0, 0.58f, 0}, {0.47f, 0.37f, 0.47f}, bronze);
    block({0, 0.81f, 0}, {0.59f, 0.15f, 0.59f}, limestone);
    block({0, 0.90f, 0}, {0.24f, 0.06f, 0.24f}, ink);
}

float CourtyardFountain::random(float low, float high) {
    return std::uniform_real_distribution<float>(low, high)(random_);
}

void CourtyardFountain::respawn(Drop& drop) {
    const float azimuth = random(0, kTau);
    const float tilt = glm::radians(random(kMinTiltDegrees, kMaxTiltDegrees));
    const float speed = random(kMinLaunchMetresPerSecond, kMaxLaunchMetresPerSecond);
    const float horizontal = speed * std::sin(tilt);
    drop = {{0, kNozzleHeight, 0},
            {horizontal * std::cos(azimuth), speed * std::cos(tilt), horizontal * std::sin(azimuth)},
            0, random(kMinLifetimeSeconds, kMaxLifetimeSeconds)};
}

void CourtyardFountain::step(Drop& drop) {
    constexpr float dt = static_cast<float>(kParticleStepSeconds);
    const Vec acceleration = Vec{0, -kGravityMetresPerSecondSquared, 0} - kDragPerSecond * drop.velocity;
    drop.position += drop.velocity * dt;
    drop.velocity += acceleration * dt;
    drop.age += dt;
    if (drop.age >= drop.lifetime || drop.position.y <= kWaterHeight) respawn(drop);
}

void CourtyardFountain::reset() {
    random_.seed(kFountainSeed);
    unusedSeconds_ = 0.0;
    for (std::size_t i = 0; i < drops_.size(); ++i) {
        auto& drop = drops_[i];
        respawn(drop);
        // Stagger the initial ages so the first frame already shows a full plume.
        const double seconds = kMaxLifetimeSeconds * i / drops_.size();
        for (int j = 0; j < static_cast<int>(seconds / kParticleStepSeconds); ++j) step(drop);
    }
}

void CourtyardFountain::update(float dt) {
    unusedSeconds_ += dt;
    while (unusedSeconds_ >= kParticleStepSeconds) {
        for (auto& drop : drops_) step(drop);
        unusedSeconds_ -= kParticleStepSeconds;
    }
}

void CourtyardFountain::draw() const {
    MatrixFrame basin;
    glTranslatef(kCenter.x, kCenter.y, kCenter.z);
    Finish spray({0.52f, 0.65f, 0.70f}, 60);
    meshBegin(GL_QUADS);
    for (const auto& drop : drops_) {
        const float age = drop.age / drop.lifetime;
        const float width = 0.031f - 0.016f * age;
        const Vec tail = drop.position - kStreakSeconds * drop.velocity;
        const Vec bright = glm::mix(Vec{0.86f, 0.98f, 1.0f}, Vec{0.21f, 0.70f, 0.84f}, age);
        for (const Vec axis : {Vec{width, 0, 0}, Vec{0, 0, width}}) {
            const Vec cross = glm::cross(axis, drop.velocity);
            const Vec n = glm::dot(cross, cross) > 1e-14f ? glm::normalize(cross) : Vec{0, 1, 0};
            meshNormal(n.x, n.y, n.z);
            color(0.68f * bright);
            vertex(tail - 0.45f * axis);
            vertex(tail + 0.45f * axis);
            color(bright);
            vertex(drop.position + axis);
            vertex(drop.position - axis);
        }
    }
    meshEnd();
}

}  // namespace team06
