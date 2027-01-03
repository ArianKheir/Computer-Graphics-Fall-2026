#include "MeshNormals.h"

namespace team06 {
namespace {

struct OverlayState {
    bool active = false;
    bool surface = false;
    unsigned submitted = 0;
    glm::vec3 normal{0, 1, 0};
    glm::mat3 eyeToModel{1};
};

thread_local OverlayState overlay;

}  // namespace

NormalOverlay::NormalOverlay() {
    overlay = {};
    overlay.active = true;
}

NormalOverlay::~NormalOverlay() {
    overlay.active = false;
}

bool drawingNormalOverlay() {
    return overlay.active;
}

void meshBegin(GLenum primitive) {
    if (!overlay.active) {
        glBegin(primitive);
        return;
    }
    overlay.surface = primitive != GL_LINES && primitive != GL_LINE_LOOP && primitive != GL_LINE_STRIP;
    if (!overlay.surface) return;
    glm::mat4 matrix;
    glGetFloatv(GL_MODELVIEW_MATRIX, &matrix[0][0]);
    overlay.eyeToModel = glm::inverse(glm::mat3(matrix));
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.09f, 0.96f, 0.82f);
    glNormal3f(0, 1, 0);
    glBegin(GL_LINES);
}

void meshEnd() {
    if (!overlay.active) {
        glEnd();
    } else if (overlay.surface) {
        glEnd();
        glPopAttrib();
    }
}

void meshNormal(float x, float y, float z) {
    if (overlay.active) overlay.normal = {x, y, z};
    else glNormal3f(x, y, z);
}

void meshVertex(float x, float y, float z) {
    if (!overlay.active) {
        glVertex3f(x, y, z);
        return;
    }
    if (!overlay.surface || overlay.submitted++ % 9 != 0) return;
    const auto normal = glm::transpose(overlay.eyeToModel) * overlay.normal;
    if (glm::dot(normal, normal) < 1e-10f) return;
    // Convert a constant-length eye-space normal displacement back to this local frame.
    const auto delta = overlay.eyeToModel * (0.25f * glm::normalize(normal));
    glVertex3f(x, y, z);
    glVertex3f(x + delta.x, y + delta.y, z + delta.z);
}

}  // namespace team06
