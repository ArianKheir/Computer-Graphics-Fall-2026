#pragma once

#include <citylab/CityLab.h>
#include <vector>

namespace team25::surface {

struct Finish {
    float specular;
    float shininess;
};

constexpr Finish kMatte{0.0f, 0.0f};
constexpr Finish kPaint{0.35f, 12.0f};
constexpr Finish kPolished{0.90f, 80.0f};

// Ambient and diffuse follow glColor. Keep highlights local to each assembly.
class Material {
public:
    explicit Material(Finish finish) {
        glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
        const float s = finish.specular;
        const GLfloat highlight[]{s, s, s, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, highlight);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, finish.shininess);
    }
    ~Material() { glPopAttrib(); }
    Material(const Material&) = delete;
    Material& operator=(const Material&) = delete;
};

// Capture the actual submitted normals, then draw them under the same model
// transform after glEnd. No storage is allocated in the ordinary drawing mode.
class Mesh {
public:
    explicit Mesh(bool show, glm::vec3 scale = glm::vec3(1.0f)) : show_(show), scale_(scale) {}

    void vertex(glm::vec3 p, glm::vec3 n) {
        glNormal3fv(glm::value_ptr(n));
        glVertex3fv(glm::value_ptr(p));
        if (show_) lines_.push_back({p, n});
    }

    void quad(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d) {
        const auto cross = glm::cross(b - a, c - a);
        if (glm::dot(cross, cross) < 1e-14f) return;
        const auto normal = glm::normalize(cross);
        vertex(a, normal);
        vertex(b, normal);
        vertex(c, normal);
        vertex(d, normal);
    }

    void drawNormals(float length) const {
        if (lines_.empty()) return;
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glLineWidth(1.0f);
        glBegin(GL_LINES);
        for (const auto& line : lines_) {
            // Inverse-transpose normal, then undo the scale applied to the line.
            const auto offset = length * glm::normalize(line.normal / scale_) / scale_;
            glColor3f(0.0f, 0.85f, 1.0f);
            glVertex3fv(glm::value_ptr(line.point));
            glColor3f(1.0f, 1.0f, 0.20f);
            glVertex3fv(glm::value_ptr(line.point + offset));
        }
        glEnd();
        glPopAttrib();
    }

private:
    struct Line { glm::vec3 point, normal; };
    bool show_;
    glm::vec3 scale_;
    std::vector<Line> lines_;
};

}  // namespace team25::surface
