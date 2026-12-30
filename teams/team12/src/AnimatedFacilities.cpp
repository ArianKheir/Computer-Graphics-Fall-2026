#include "Materials.h"
#include "Textures.h"
#include "AnimatedFacilities.h"
#include "Plaza.h"

#include <algorithm>
#include <cmath>

#include <citylab/Shapes.h>

namespace team12 {
namespace {

constexpr glm::vec3 asphalt{0.25f, 0.27f, 0.29f};
constexpr glm::vec3 laneYellow{0.97f, 0.69f, 0.15f};
constexpr glm::vec3 tireRubber{0.12f, 0.13f, 0.15f};
constexpr glm::vec3 cartGlass{0.23f, 0.37f, 0.44f};
constexpr float wheelRadius = 0.34f;
constexpr float cartTravel = 15.0f;
constexpr float shutterOpenDegrees = 70.0f;
constexpr float barrierOpenDegrees = 85.0f;
constexpr float driveDuration = 9.0f;
constexpr float returnStart = 13.0f;
constexpr double cycleDuration = returnStart + driveDuration;
constexpr double firstParkingStart = 0.55;
constexpr double scheduledPause = 8.0;
constexpr float laneHeight = 0.122f;

// Integrate the smoothstep speed ramp. Each endpoint ramp is one second and
// contributes half a second at cruise speed to the total distance.
float driveFraction(float time) {
    const auto accelerationDistance = [](float t) {
        const float tSquared = t * t;
        return tSquared * t * (1.0f - 0.5f * t);
    };

    const float elapsed = std::clamp(time, 0.0f, driveDuration);
    constexpr float cruiseEquivalentTime = driveDuration - 1.0f;
    if (elapsed < 1.0f) return accelerationDistance(elapsed) / cruiseEquivalentTime;
    if (elapsed > driveDuration - 1.0f) {
        return 1.0f - accelerationDistance(driveDuration - elapsed) / cruiseEquivalentTime;
    }
    return (elapsed - 0.5f) / cruiseEquivalentTime;
}

float driveBarrier(float time) {
    constexpr float beginOpening = 0.6f;
    constexpr float beginClosing = 7.0f;
    constexpr float easingSeconds = 2.0f;
    return barrierOpenDegrees * (smoothUnit((time - beginOpening) / easingSeconds) -
                                 smoothUnit((time - beginClosing) / easingSeconds));
}

void drawShutter(const Footprint& office, float angle) {
    const ScopedMatrix booth;
    glTranslatef(office.center.x, 0.0f, office.center.y);
    glRotatef(ticketOfficeYaw, 0.0f, 1.0f, 0.0f);
    const float scale = office.size.x / ticketOfficeSize.x;
    glScalef(scale, scale, scale);
    const glm::vec3 p{-1.215f, 2.12f, 1.675f};  // Hinge in ticket office coordinates.
    drawBox(p, {1.99f, 0.085f, 0.10f}, palette::steel);
    {
        const ScopedMatrix shutter;
        glTranslatef(p.x, p.y, p.z);  // T(p)
        glRotatef(angle, 1.0f, 0.0f, 0.0f);  // R
        glTranslatef(-p.x, -p.y, -p.z);  // T(-p)
        drawBox(p + glm::vec3{0, -0.53f, 0.0f}, {1.99f, 1.04f, 0.055f}, palette::steel);
        for (float offset : {0.22f, 0.43f, 0.64f, 0.85f}) {
            drawBox(p + glm::vec3{0, -offset, 0.034f}, {1.97f, 0.045f, 0.025f}, palette::concrete);
        }
        drawBox(p + glm::vec3{0, -0.95f, 0.068f}, {0.32f, 0.06f, 0.10f}, palette::facadeWhite);
    }
}

// Public traffic enters along -Z between x=74 and x=77. The reader
// sits on the driver's left, upstream of the arm and clear of the crossing.
constexpr glm::vec3 reader{74.f,.126f,-4.25f};
constexpr glm::vec3 cabinet{77.47f,.143f,-7.f};

void drawEntryGate(EntryGateState state, float scale) {
    using namespace plazaPalette;
    const ScopedMatrix frame;
    glScalef(scale,1,scale);
    const auto light = [](glm::vec3 p,glm::vec3 size,glm::vec3 color) {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);
        drawBox(p,size,color);
        glPopAttrib();
    };
    const glm::vec3 stop = state.green ? glm::vec3{.24f,.04f,.04f} : glm::vec3{1,.055f,.025f};
    const glm::vec3 go = state.green ? glm::vec3{.08f,1,.33f} : glm::vec3{.02f,.18f,.09f};
    {
        const ScopedMatrix terminal;
        glTranslatef(reader.x,reader.y,reader.z);
        drawBox({0,.05f,0},{.42f,.10f,1.25f},palette::concrete);
        drawBox({0,.51f,0},{.16f,.82f,.18f},graphite);
        drawBox({.04f,1.15f,0},{.31f,.46f,.35f},red);
        drawBox({.21f,1.15f,0},{.03f,.40f,.31f},graphite);
        light({.228f,1.23f,0},{.006f,.115f,.23f},{.32f,.82f,.93f});
        drawBox({.232f,1.06f,0},{.014f,.025f,.19f},metal);
        light({.04f,1.29f,.18f},{.23f,.045f,.01f},state.green ? go : stop);
    }
    drawPad({{75.55f,-3.3f},{2.63f,.18f}},.147f,white);
    glTranslatef(cabinet.x,cabinet.y,cabinet.z);
    drawBox({0,.055f,0},{.48f,.11f,.54f},graphite);
    drawBox({0,.68f,0},{.40f,1.14f,.44f},white);
    drawBox({0,1.30f,0},{.44f,.10f,.47f},red);
    drawBox({0,.56f,.23f},{.32f,.68f,.02f},graphite);
    light({0,.71f,.247f},{.23f,.125f,.014f},stop);
    light({0,.51f,.247f},{.23f,.125f,.014f},go);
    for (float y : {.29f,.33f,.37f}) drawBox({0,y,.244f},{.21f,.014f,.008f},metal);

    // The spindle projects beyond the front panel so the arm clears the cabinet.
    glTranslatef(0,1.09f,.22f);
    const auto spindle = [](float z,float radius,float length,glm::vec3 color) {
        const ScopedMatrix axis;
        glTranslatef(0,0,z);
        glRotatef(90,1,0,0);
        glColor3f(color.r,color.g,color.b);
        citylab::shapes::cylinder(radius,length,12);
    };
    spindle(0,.14f,.095f,graphite);
    spindle(.095f,.115f,.105f,metal);
    spindle(.20f,.056f,.018f,graphite);
    glRotatef(-state.degrees,0,0,1);
    drawBox({-.155f,0,.147f},{.16f,.166f,.098f},graphite);
    // Adjacent painted sections share end planes, with no overlapping sleeves.
    for (int i=0;i<11;++i) {
        drawBox({-.375f-.28f*i,0,.147f},{.28f,.126f,.082f},i%2 ? red : white);
    }
}

void drawBarrier(float angle) {
    constexpr glm::vec3 pivot{0.0f, 1.07f, -1.60f};
    drawBox({0, 0.08f, -1.60f}, {0.52f, 0.16f, 0.43f}, palette::concrete);
    drawBox({0, 0.61f, -1.60f}, {0.33f, 1.03f, 0.36f}, palette::steel);
    drawBox({0, 0.50f, 1.59f}, {0.13f, 1.00f, 0.13f}, palette::steel);
    drawBox({0, 0.98f, 1.59f}, {0.24f, 0.08f, 0.25f}, laneYellow);
    const ScopedMatrix arm;
    glTranslatef(pivot.x, pivot.y, pivot.z);
    glRotatef(-angle, 1.0f, 0.0f, 0.0f);
    drawBox({0, 0, 1.60f}, {0.10f, 0.15f, 3.20f}, palette::facadeWhite);
    for (float z : {0.38f, 1.14f, 1.90f, 2.66f}) {
        drawBox({0, 0, z}, {0.107f, 0.159f, 0.37f}, palette::facadeRed);
    }
}

void drawCartBody() {
    drawBox({0, 0.54f, 0}, {2.79f, 0.29f, 1.26f}, palette::steel);
    { const ScopedMaterial finish{semiGloss}; drawBox({0.91f, 0.82f, 0}, {0.95f, 0.34f, 1.25f}, palette::facadeRed); }
    { const ScopedMaterial finish{polished}; drawBox({0.66f, 1.21f, 0}, {0.78f, 0.48f, 1.09f}, cartGlass); }
    drawBox({0.61f, 1.49f, 0}, {1.03f, 0.13f, 1.20f}, palette::facadeWhite);

    { const ScopedMaterial finish{semiGloss}; drawBox({-0.58f, 0.81f, 0}, {1.41f, 0.24f, 1.11f}, palette::facadeRed); }
    drawBox({-0.89f, 1.03f, 0}, {0.72f, 0.23f, 0.83f}, palette::steel);
    { const ScopedMaterial finish{semiGloss}; drawBox({-1.30f, 0.86f, 0}, {0.14f, 0.30f, 1.22f}, palette::facadeRed); }

}

void drawWheel() {
    {
        const ScopedMatrix axis;
        glTranslatef(0.0f, 0.0f, -0.095f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glColor3f(tireRubber.r, tireRubber.g, tireRubber.b);
        citylab::shapes::cylinder(wheelRadius, 0.19f, 8);
    }
    for (float z : {-0.101f, 0.101f}) {
        drawBox({0.065f, 0.0f, z}, {0.29f, 0.055f, 0.022f}, palette::facadeWhite);
    }
}

void drawLaneRails() {
    const ScopedMaterial finish{polished};
    constexpr float railZ = 1.76f;
    for (float side : {-1.0f, 1.0f}) {
        const float railX = side * 4.82f;
        drawBox({railX, 0.67f, railZ}, {8.69f, 0.12f, 0.12f}, palette::steel);
        for (float offset : {-4.22f, 0.0f, 4.22f}) {
            drawBox({railX + offset, 0.39f, railZ}, {0.13f, 0.78f, 0.13f}, palette::steel);
        }
    }
}

void drawValidationPedestal(float railSide) {
    drawBox({0,.45f,0},{.31f,.90f,.48f},palette::steel);
    drawBox({0,.91f,0},{.34f,.09f,.48f},palette::facadeRed);
    drawBox({railSide,.43f,0},{.095f,.86f,.095f},palette::steel);
    drawBox({railSide,.88f,0},{.10f,.08f,1.55f},palette::steel);
}

void drawTurnstileRotor() {
    drawBox({}, {.23f,.16f,.23f}, palette::facadeRed);
    for (float degrees : {0.0f, 120.0f, 240.0f}) {
        const ScopedMatrix arm;
        glRotatef(degrees,0,1,0);
        drawBox({.30f,0,0},{.59f,.085f,.085f},palette::facadeWhite);
    }
}

}  // namespace

EntryGateState sampleEntryGate(double seconds) {
    constexpr double closed = 8, travel = 1.5, open = 5;
    constexpr double raised = closed + travel, lowering = raised + open;
    const double t = std::fmod(seconds,lowering + travel);
    if (t < closed) return {};
    if (t < raised) return {90.f*smoothUnit(float((t-closed)/travel)),false};
    if (t < lowering) return {90.f,true};
    return {90.f*smoothUnit(float((lowering+travel-t)/travel)),false};
}

void AnimatedFacilities::init(citylab::Context& ctx, const StadiumLayout& layout) {
    if (!admission_.load(ctx.assetPath("assets/turnstile-keyframes.txt"))) {
        ctx.log("Could not read turnstile keyframes. Using the default admission cycle.");
    }

    const float scale = layout.outerSize.x / 112.0f;
    for (std::size_t i = 0; i < layout.turnstiles.size(); ++i) {
        const auto center = layout.turnstiles[i];
        const float side = i == 0 ? -1.0f : 1.0f;
        const glm::vec3 origin{center.x,.12f,center.y};
        ctx.addCollider(origin + glm::vec3{-.16f,0,-.24f}*scale,
                        origin + glm::vec3{.16f,.97f,.24f}*scale);
        const auto rail = origin + glm::vec3{side*.88f*scale,0,0};
        ctx.addCollider(rail + glm::vec3{-.055f,0,-.78f}*scale,
                        rail + glm::vec3{.055f,.93f,.78f}*scale);
    }
    ctx.addCollider({(reader.x-.21f)*scale,0,(reader.z-.625f)*scale},
                    {(reader.x+.23f)*scale,1.52f,(reader.z+.625f)*scale});
    validationPedestalLeft_.compile([] { drawValidationPedestal(-.88f); });
    validationPedestalRight_.compile([] { drawValidationPedestal(.88f); });
    turnstileRotor_.compile(drawTurnstileRotor);
    const float laneScale = layout.serviceLane.size.x / serviceLaneSize.x;
    const auto laneOrigin = glm::vec3{layout.serviceLane.center.x, laneHeight, layout.serviceLane.center.y};
    ctx.addCollider(laneOrigin + glm::vec3{-0.26f, 0, -1.82f} * laneScale,
                    laneOrigin + glm::vec3{0.26f, 1.13f, -1.38f} * laneScale);
    for (float side : {-1.0f, 1.0f}) {
        const float railX = side * 4.82f;
        ctx.addCollider(laneOrigin + glm::vec3{railX - 4.35f, 0, 1.69f} * laneScale,
                        laneOrigin + glm::vec3{railX + 4.35f, 0.78f, 1.83f} * laneScale);
    }
    cartBody_.compile(drawCartBody);
    wheel_.compile(drawWheel);
    reset();
}

void AnimatedFacilities::reset() {
    entryGate_ = {};
    shutter_ = EasedAngle{};
    admissionElapsed_ = 0.0f;
    admissionBaseAngle_ = 0.0f;
    admissionActive_ = false;
    parkingStart_ = nextParkingStart_ = firstParkingStart;
    parkingActive_ = false;
    parkingRequested_ = false;
    cartDistance_ = 0.0f;
    barrierAngle_ = 0.0f;
}

void AnimatedFacilities::update(const citylab::Frame& frame, bool toggleShutter, bool admit, bool requestVehicle) {
    // Zone seconds are independent of the accelerated daylight clock.
    entryGate_ = sampleEntryGate(frame.time);
    if (toggleShutter) shutter_.toggle(shutterOpenDegrees);
    shutter_.update(frame.dt);

    if (admit && !admissionActive_) {
        admissionActive_ = true;
        admissionElapsed_ = 0.0f;
    }
    if (admissionActive_) {
        admissionElapsed_ += frame.dt;
        if (admissionElapsed_ >= admission_.duration()) {
            admissionBaseAngle_ = std::fmod(admissionBaseAngle_ + admission_.travel(), 360.0f);
            admissionElapsed_ = 0.0f;
            admissionActive_ = false;
        }
    }

    parkingRequested_ = parkingRequested_ || requestVehicle;
    if (parkingActive_ && frame.time >= parkingStart_ + cycleDuration) {
        parkingActive_ = false;
        cartDistance_ = 0.0f;
        barrierAngle_ = 0.0f;
        nextParkingStart_ = parkingStart_ + cycleDuration + scheduledPause;
    }
    if (!parkingActive_ && (parkingRequested_ || frame.time >= nextParkingStart_)) {
        parkingStart_ = parkingRequested_ ? frame.time : nextParkingStart_;
        parkingRequested_ = false;
        parkingActive_ = true;
    }
    if (parkingActive_) {
        const float elapsed = static_cast<float>(frame.time - parkingStart_);
        const bool returning = elapsed >= returnStart;
        const float distance = returning ? 1.0f - driveFraction(elapsed - returnStart) : driveFraction(elapsed);
        cartDistance_ = cartTravel * distance;
        barrierAngle_ = driveBarrier(returning ? elapsed - returnStart : elapsed);
    }
}

void AnimatedFacilities::drawGround(const StadiumLayout& layout, GLuint asphaltTexture) const {
    drawTiledGround(layout.serviceLane, laneHeight, asphalt, asphaltTexture, 4.0f);

    const ScopedMatrix lane;
    const float laneScale = layout.serviceLane.size.x / serviceLaneSize.x;
    glTranslatef(layout.serviceLane.center.x, laneHeight, layout.serviceLane.center.y);
    glScalef(laneScale,laneScale,laneScale);
    for (float z : {-1.51f, 1.51f}) {
        drawPad({{0.0f, z}, {18.9f, 0.075f}}, 0.01f, laneYellow);
    }
}

glm::vec3 AnimatedFacilities::cartPosition(const StadiumLayout& layout) const {
    const auto center = layout.serviceLane.center;
    const float scale = layout.serviceLane.size.x / serviceLaneSize.x;
    return {center.x + scale * (cartDistance_ - 0.5f * cartTravel), laneHeight, center.y};
}

std::array<std::array<glm::vec3,2>,2> AnimatedFacilities::barrierSegments(const StadiumLayout& layout) const {
    const float laneScale = layout.serviceLane.size.x/serviceLaneSize.x;
    const glm::vec3 laneCenter{layout.serviceLane.center.x,laneHeight,layout.serviceLane.center.y};
    const auto serviceA = laneCenter + laneScale*glm::vec3{0,1.07f,-1.60f};
    const float lifting = glm::radians(barrierAngle_);
    const auto serviceB = serviceA + 3.2f*laneScale*glm::vec3{0,std::sin(lifting),std::cos(lifting)};
    const float scale = layout.outerSize.x/112.f;
    const glm::vec3 entryA{cabinet.x*scale,cabinet.y+1.09f,(cabinet.z+.367f)*scale};
    const float entryLift = glm::radians(entryGate_.degrees);
    const auto entryB = entryA + 3.315f*glm::vec3{-scale*std::cos(entryLift),std::sin(entryLift),0};
    return {{{serviceA,serviceB},{entryA,entryB}}};
}

void AnimatedFacilities::draw(const StadiumLayout& layout, float night, double time) const {
    drawShutter(layout.ticketOffice, shutter_.value());
    const float scale = layout.outerSize.x / 112.0f;
    drawEntryGate(entryGate_,scale);
    const float angle = admissionBaseAngle_ + admission_.sample(admissionElapsed_);
    for (std::size_t i = 0; i < layout.turnstiles.size(); ++i) {
        const ScopedMatrix gate;
        const auto center = layout.turnstiles[i];
        glTranslatef(center.x,.123f,center.y);
        glScalef(scale,scale,scale);
        const bool left = i == 0;
        const auto& pedestal = left ? validationPedestalLeft_ : validationPedestalRight_;
        pedestal.draw([&] { drawValidationPedestal(left ? -.88f : .88f); });
        {
            const glm::vec3 green{.28f,.82f,.48f};
            const float flash = admissionActive_ ? 1.f-smoothUnit(admissionElapsed_/.85f) : 0.f;
            const ScopedMaterial readerLight{emissive, green*(night*flash*.65f)};
            drawBox({0,.962f,.09f},{.16f,.018f,.12f},glm::mix(green,glm::vec3{.62f,1.f,.75f},flash));
        }
        glTranslatef(0,.76f,-.265f);
        glRotatef(left ? 180.0f-angle : angle,0,1,0);
        const ScopedMaterial finish{polished};
        turnstileRotor_.draw(drawTurnstileRotor);
    }
    const ScopedMatrix lane;
    const float laneScale = layout.serviceLane.size.x / serviceLaneSize.x;
    glTranslatef(layout.serviceLane.center.x, laneHeight, layout.serviceLane.center.y);
    glScalef(laneScale, laneScale, laneScale);
    drawBarrier(barrierAngle_);
    drawLaneRails();

    const ScopedMatrix cart;
    glTranslatef(cartDistance_ - 0.5f * cartTravel, 0, 0);
    drawUnderbodyShade(.004f/laneScale,{2.56f,1.14f});
    cartBody_.draw(drawCartBody);
    const bool moving = parkingActive_;
    const float pulse = moving ? .20f + .80f*std::pow(std::sin(float(time)*6.f),2.f) : 0.f;
    {
        const ScopedMaterial beacon{emissive, glm::vec3{1,.35f,.015f}*(night*pulse)};
        drawBox({.64f,1.58f,0},{.20f,.10f,.24f},laneYellow);
    }
    for (const float end : {-1.f,1.f}) {
        const auto color = end > 0 ? glm::vec3{.78f,.72f,.54f} : glm::vec3{.68f,.06f,.035f};
        const ScopedMaterial lens{emissive, color*(moving ? night*.72f : 0.f)};
        for (float z : {-.42f,.42f}) drawBox({end*1.395f,.83f,z},{.046f,.10f,.18f},color);
    }
    const float wheelDegrees = glm::degrees(cartDistance_ / wheelRadius);
    for (float x : {-0.95f, 0.95f}) {
        for (float z : {-0.62f, 0.62f}) {
            const ScopedMatrix wheel;
            glTranslatef(x, wheelRadius, z);
            glRotatef(-wheelDegrees, 0.0f, 0.0f, 1.0f);
            wheel_.draw(drawWheel);
        }
    }
}

}  // namespace team12
