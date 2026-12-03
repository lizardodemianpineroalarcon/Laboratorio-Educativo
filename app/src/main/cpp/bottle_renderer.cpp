#include "bottle_renderer.h"

#include <cmath>
#include <algorithm>
#include <cstddef>

namespace {

const char* vertexShaderSource = R"(
attribute vec3 aPosition;

uniform mat4 uMVP;

void main() {
    gl_Position = uMVP * vec4(aPosition, 1.0);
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
      width(1),
      height(1),
      type(TEST_TUBE),
      rotationX(0.0f),
      rotationY(0.0f) {
}

void BottleRenderer::initialize() {
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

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

    glBindAttribLocation(program, 0, "aPosition");

    glLinkProgram(program);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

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

void BottleRenderer::createMesh() {
    vertices.clear();

    const int segments = 64;

    std::vector<float> profile;

    if (type == TEST_TUBE) {
        profile = {
            {0.20f}, {-0.75f},
            {0.22f}, {-0.65f},
            {0.22f}, {0.65f},
            {0.20f}, {0.72f}
        };
    }
    else if (type == ERLENMEYER) {
        profile = {
            0.55f, -0.70f,
            0.62f, -0.55f,
            0.18f, 0.30f,
            0.16f, 0.70f
        };
    }
    else {
        profile = {
            0.60f, -0.70f,
            0.60f, 0.70f
        };
    }

    // Perfil básico para el futuro modelado de vidrio.
    // La geometría definitiva de las paredes huecas
    // se añadirá en la siguiente etapa.

    for (size_t i = 0; i + 1 < profile.size(); i += 2) {
        float radius = profile[i];
        float y = profile[i + 1];

        for (int j = 0; j <= segments; j++) {
            float angle =
                6.2831853f * j / segments;

            vertices.push_back(
                radius * std::cos(angle)
            );

            vertices.push_back(y);

            vertices.push_back(
                radius * std::sin(angle)
            );
        }
    }
}

void BottleRenderer::render() {
    if (!program || vertices.empty()) return;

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

    glEnable(GL_BLEND);
    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    glDepthMask(GL_FALSE);

    glUniform4f(
        colorLocation,
        0.70f,
        0.88f,
        1.0f,
        0.16f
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

    // Superficie translúcida de prototipo.
    glDrawArrays(
        GL_TRIANGLE_STRIP,
        0,
        static_cast<GLsizei>(vertices.size() / 3)
    );

    // Contorno brillante.
    glUniform4f(
        colorLocation,
        0.85f,
        0.95f,
        1.0f,
        0.75f
    );

    glDrawArrays(
        GL_LINE_STRIP,
        0,
        static_cast<GLsizei>(vertices.size() / 3)
    );

    glDisableVertexAttribArray(positionLocation);

    glDepthMask(GL_TRUE);
}
