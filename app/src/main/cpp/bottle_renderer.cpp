#include "bottle_renderer.h"

#include <cmath>
#include <algorithm>
#include <cstddef>

namespace {

constexpr float PI = 3.14159265359f;
constexpr int SEGMENTS = 64;

const char* vertexShaderSource = R"(
attribute vec3 aPosition;

uniform mat4 uMVP;
uniform float uPointSize;

void main() {
    gl_Position = uMVP * vec4(aPosition, 1.0);
    gl_PointSize = uPointSize;
}
)";

const char* fragmentShaderSource = R"(
precision mediump float;

uniform vec4 uColor;

void main() {
    gl_FragColor = uColor;
}
)";

GLuint compileShader(GLenum type, const char* source) {

    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

void multiplyMatrix(
    const float* a,
    const float* b,
    float* result
) {

    for (int row = 0; row < 4; row++) {

        for (int column = 0; column < 4; column++) {

            result[column * 4 + row] = 0.0f;

            for (int k = 0; k < 4; k++) {

                result[column * 4 + row] +=
                    a[k * 4 + row] *
                    b[column * 4 + k];
            }
        }
    }
}

}

BottleRenderer::BottleRenderer()
    : program(0),
      positionLocation(-1),
      colorLocation(-1),
      matrixLocation(-1),
      pointSizeLocation(-1),
      width(1),
      height(1),
      type(TEST_TUBE),
      rotationX(0.0f),
      rotationY(0.0f),
      particleSize(50.0f),
      heating(false) {
}

void BottleRenderer::initialize() {

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    createShader();
    createMesh();
}

void BottleRenderer::createShader() {

    GLuint vertex = compileShader(
        GL_VERTEX_SHADER,
        vertexShaderSource
    );

    GLuint fragment = compileShader(
        GL_FRAGMENT_SHADER,
        fragmentShaderSource
    );

    if (!vertex || !fragment) {

        if (vertex) glDeleteShader(vertex);
        if (fragment) glDeleteShader(fragment);

        return;
    }

    if (program) {
        glDeleteProgram(program);
        program = 0;
    }

    program = glCreateProgram();

    glAttachShader(program, vertex);
    glAttachShader(program, fragment);

    glBindAttribLocation(
        program,
        0,
        "aPosition"
    );

    glLinkProgram(program);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint success = GL_FALSE;

    glGetProgramiv(
        program,
        GL_LINK_STATUS,
        &success
    );

    if (!success) {

        glDeleteProgram(program);
        program = 0;

        return;
    }

    positionLocation =
        glGetAttribLocation(program, "aPosition");

    colorLocation =
        glGetUniformLocation(program, "uColor");

    matrixLocation =
        glGetUniformLocation(program, "uMVP");

    pointSizeLocation =
        glGetUniformLocation(program, "uPointSize");
}

void BottleRenderer::resize(int w, int h) {

    width = std::max(1, w);
    height = std::max(1, h);

    glViewport(0, 0, width, height);
}

void BottleRenderer::rotate(float dx, float dy) {

    rotationY += dx * 0.5f;
    rotationX += dy * 0.5f;

    rotationX = std::max(
        -85.0f,
        std::min(85.0f, rotationX)
    );
}

void BottleRenderer::setBottleType(int bottleType) {

    if (bottleType >= TEST_TUBE &&
        bottleType <= BEAKER) {

        type = bottleType;
        createMesh();
    }
}

void BottleRenderer::setParticleSize(float size) {

    particleSize = std::max(
        0.0f,
        std::min(100.0f, size)
    );
}

void BottleRenderer::setHeating(bool enabled) {

    heating = enabled;
}

void BottleRenderer::addSubstance(
    const std::string& category,
    const std::string& substance
) {

    if (substance.empty()) {
        return;
    }

    if (substanceNames.size() >= 500) {
        return;
    }

    substanceCategories.push_back(category);
    substanceNames.push_back(substance);
}

void BottleRenderer::removeContent(float amount) {

    if (amount <= 0.0f || substanceNames.empty()) {
        return;
    }

    size_t removeCount = static_cast<size_t>(
        std::ceil(amount)
    );

    removeCount = std::min(
        removeCount,
        substanceNames.size()
    );

    while (removeCount > 0) {

        substanceNames.pop_back();
        substanceCategories.pop_back();

        removeCount--;
    }
}

void BottleRenderer::createMesh() {

    vertices.clear();

    std::vector<float> profile;

    // TUBO DE ENSAYO
    if (type == TEST_TUBE) {

        profile = {
            0.00f, -0.78f,
            0.08f, -0.77f,
            0.15f, -0.73f,
            0.20f, -0.65f,
            0.21f, -0.55f,
            0.21f, 0.65f,
            0.20f, 0.73f
        };
    }

    // MATRAZ ERLENMEYER
    else if (type == ERLENMEYER) {

        profile = {
            0.00f, -0.75f,
            0.25f, -0.75f,
            0.43f, -0.72f,
            0.55f, -0.60f,
            0.60f, -0.43f,
            0.52f, -0.22f,
            0.30f, 0.18f,
            0.17f, 0.43f,
            0.16f, 0.70f,
            0.17f, 0.75f
        };
    }

    // VASO GRADUADO ANCHO
    else {

        profile = {
            0.00f, -0.72f,
            0.38f, -0.72f,
            0.52f, -0.70f,
            0.55f, -0.62f,
            0.60f, 0.63f,
            0.61f, 0.72f
        };
    }

    const size_t ringCount = profile.size() / 2;

    // 1. CREAR LOS ANILLOS
    for (size_t i = 0; i < ringCount; i++) {

        float radius = profile[i * 2];
        float y = profile[i * 2 + 1];

        for (int j = 0; j < SEGMENTS; j++) {

            float angle =
                2.0f * PI * j / SEGMENTS;

            vertices.push_back(
                radius * std::cos(angle)
            );

            vertices.push_back(y);

            vertices.push_back(
                radius * std::sin(angle)
            );
        }
    }

    // 2. CREAR LAS CONEXIONES LATERALES
    for (size_t i = 0; i + 1 < ringCount; i++) {

        float r1 = profile[i * 2];
        float y1 = profile[i * 2 + 1];

        float r2 = profile[(i + 1) * 2];
        float y2 = profile[(i + 1) * 2 + 1];

        for (int j = 0; j < SEGMENTS; j++) {

            float angle =
                2.0f * PI * j / SEGMENTS;

            float x1 = r1 * std::cos(angle);
            float z1 = r1 * std::sin(angle);

            float x2 = r2 * std::cos(angle);
            float z2 = r2 * std::sin(angle);

            vertices.push_back(x1);
            vertices.push_back(y1);
            vertices.push_back(z1);

            vertices.push_back(x2);
            vertices.push_back(y2);
            vertices.push_back(z2);
        }
    }
}

void BottleRenderer::renderParticles(
    const float* mvp
) {

    if (substanceNames.empty()) {
        return;
    }

    particleVertices.clear();

    const size_t count = substanceNames.size();

    for (size_t i = 0; i < count; i++) {

        float angle =
            static_cast<float>(i) * 2.3999632f;

        float radius =
            0.08f + 0.025f *
            static_cast<float>(i % 7);

        float x = radius * std::cos(angle);
        float z = radius * std::sin(angle);

        float y =
            -0.55f +
            0.12f * static_cast<float>(i % 8);

        particleVertices.push_back(x);
        particleVertices.push_back(y);
        particleVertices.push_back(z);
    }

    glUniformMatrix4fv(
        matrixLocation,
        1,
        GL_FALSE,
        mvp
    );

    if (heating) {

        glUniform4f(
            colorLocation,
            1.0f,
            0.35f,
            0.12f,
            1.0f
        );

    } else {

        glUniform4f(
            colorLocation,
            0.25f,
            0.85f,
            1.0f,
            1.0f
        );
    }

    glUniform1f(
        pointSizeLocation,
        2.0f + particleSize * 0.08f
    );

    glVertexAttribPointer(
        positionLocation,
        3,
        GL_FLOAT,
        GL_FALSE,
        0,
        particleVertices.data()
    );

    glDrawArrays(
        GL_POINTS,
        0,
        static_cast<GLsizei>(count)
    );
}

void BottleRenderer::render() {

    glClearColor(
        0.035f,
        0.045f,
        0.065f,
        1.0f
    );

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    if (!program || vertices.empty()) {
        return;
    }

    glUseProgram(program);

    float aspect =
        static_cast<float>(width) /
        static_cast<float>(height);

    float angleX = rotationX * 0.0174533f;
    float angleY = rotationY * 0.0174533f;

    float cx = std::cos(angleX);
    float sx = std::sin(angleX);

    float cy = std::cos(angleY);
    float sy = std::sin(angleY);

    float rotationMatrix[16] = {

        cy, sx * sy, -cx * sy, 0.0f,
        0.0f, cx, sx, 0.0f,
        sy, -sx * cy, cx * cy, 0.0f,
        0.0f, 0.0f, -2.5f, 1.0f
    };

    float projection[16] = {

        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, -1.02f, -1.0f,
        0.0f, 0.0f, -0.20f, 0.0f
    };

    if (aspect > 1.0f) {
        projection[0] /= aspect;
    } else {
        projection[5] *= aspect;
    }

    float mvp[16];

    multiplyMatrix(
        projection,
        rotationMatrix,
        mvp
    );

    glUniformMatrix4fv(
        matrixLocation,
        1,
        GL_FALSE,
        mvp
    );

    glEnableVertexAttribArray(positionLocation);

    glVertexAttribPointer(
        positionLocation,
        3,
        GL_FLOAT,
        GL_FALSE,
        0,
        vertices.data()
    );

    glLineWidth(2.0f);

    glUniform4f(
        colorLocation,
        0.75f,
        0.90f,
        1.0f,
        0.90f
    );

    const GLsizei ringCount =
        (type == TEST_TUBE) ? 7 :
        (type == ERLENMEYER) ? 10 : 6;

    const GLsizei ringVertexCount =
        ringCount * SEGMENTS;

    // DIBUJAR LOS ANILLOS
    for (GLsizei i = 0; i < ringCount; i++) {

        glDrawArrays(
            GL_LINE_LOOP,
            i * SEGMENTS,
            SEGMENTS
        );
    }

    // DIBUJAR LAS PAREDES LATERALES
    const GLsizei sideVertexCount =
        static_cast<GLsizei>(vertices.size() / 3)
        - ringVertexCount;

    glUniform4f(
        colorLocation,
        0.65f,
        0.85f,
        1.0f,
        0.85f
    );

    glDrawArrays(
        GL_LINES,
        ringVertexCount,
        sideVertexCount
    );

    // DIBUJAR LAS PARTÍCULAS
    renderParticles(mvp);

    glDisableVertexAttribArray(positionLocation);
}
