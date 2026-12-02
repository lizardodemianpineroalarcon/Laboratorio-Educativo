#include "bottle_renderer.h"

#include <cmath>
#include <cstddef>

static const float PI = 3.14159265f;

struct ProfilePoint {
    float y;
    float radius;
};

static void identity(float* m) {
    for (int i = 0; i < 16; i++) {
        m[i] = 0.0f;
    }

    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
    m[15] = 1.0f;
}

static void multiply(
    float* result,
    const float* a,
    const float* b
) {
    float temp[16];

    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            temp[col * 4 + row] = 0.0f;

            for (int k = 0; k < 4; k++) {
                temp[col * 4 + row] +=
                    a[k * 4 + row] * b[col * 4 + k];
            }
        }
    }

    for (int i = 0; i < 16; i++) {
        result[i] = temp[i];
    }
}

static void perspective(
    float* m,
    float fov,
    float aspect,
    float nearPlane,
    float farPlane
) {
    identity(m);

    float f = 1.0f / tanf(fov * 0.5f);

    m[0] = f / aspect;
    m[5] = f;
    m[10] = -(farPlane + nearPlane) /
            (farPlane - nearPlane);
    m[11] = -1.0f;
    m[14] = -(2.0f * farPlane * nearPlane) /
            (farPlane - nearPlane);
    m[15] = 0.0f;
}

BottleRenderer::BottleRenderer()
    : rotationX(0.0f),
      rotationY(0.0f),
      screenWidth(1),
      screenHeight(1),
      bottleType(TEST_TUBE),
      program(0),
      vertexBuffer(0),
      indexBuffer(0),
      positionLocation(-1),
      matrixLocation(-1),
      indexCount(0) {
}

void BottleRenderer::initialize() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    createShader();
    createBottleMesh();
}

void BottleRenderer::resize(int width, int height) {
    screenWidth = width > 0 ? width : 1;
    screenHeight = height > 0 ? height : 1;

    glViewport(0, 0, screenWidth, screenHeight);
}

void BottleRenderer::rotate(float deltaX, float deltaY) {
    rotationY += deltaX * 0.7f;
    rotationX += deltaY * 0.7f;

    if (rotationX > 85.0f) {
        rotationX = 85.0f;
    }

    if (rotationX < -85.0f) {
        rotationX = -85.0f;
    }
}

void BottleRenderer::setBottleType(BottleType type) {
    bottleType = type;
    createBottleMesh();
}

void BottleRenderer::createShader() {
    const char* vertexSource =
        "attribute vec3 aPosition;"
        "uniform mat4 uMVP;"
        "varying vec3 vPosition;"
        "void main() {"
        "    vPosition = aPosition;"
        "    gl_Position = uMVP * vec4(aPosition, 1.0);"
        "}";

    const char* fragmentSource =
        "precision mediump float;"
        "varying vec3 vPosition;"
        "void main() {"
        "    float edge = abs(vPosition.x) * 0.18;"
        "    float light = 0.78 + edge;"
        "    gl_FragColor = vec4("
        "        0.78 * light,"
        "        0.91 * light,"
        "        1.0,"
        "        0.28"
        "    );"
        "}";

    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vertexSource, nullptr);
    glCompileShader(vs);

    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fragmentSource, nullptr);
    glCompileShader(fs);

    program = glCreateProgram();

    glAttachShader(program, vs);
    glAttachShader(program, fs);

    glBindAttribLocation(program, 0, "aPosition");

    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    positionLocation =
        glGetAttribLocation(program, "aPosition");

    matrixLocation =
        glGetUniformLocation(program, "uMVP");
}

void BottleRenderer::createBottleMesh() {
    vertices.clear();
    indices.clear();

    const int segments = 48;

    std::vector<ProfilePoint> profile;

    if (bottleType == TEST_TUBE) {

        profile = {
            { -1.00f, 0.00f },
            { -0.96f, 0.12f },
            { -0.88f, 0.19f },
            { -0.76f, 0.22f },
            {  0.78f, 0.22f },
            {  0.92f, 0.23f },
            {  0.96f, 0.25f }
        };

    } else if (bottleType == ERLENMEYER) {

        profile = {
            { -1.00f, 0.00f },
            { -0.96f, 0.35f },
            { -0.82f, 0.55f },
            { -0.55f, 0.64f },
            { -0.30f, 0.57f },
            {  0.35f, 0.23f },
            {  0.82f, 0.23f },
            {  0.94f, 0.25f }
        };

    } else if (bottleType == BEAKER) {

        // Vaso de precipitados ancho.
        // Base plana, paredes ligeramente inclinadas
        // y abertura superior amplia.

        profile = {
            { -0.95f, 0.00f },
            { -0.95f, 0.43f },
            { -0.90f, 0.49f },
            { -0.82f, 0.51f },
            {  0.70f, 0.62f },
            {  0.82f, 0.64f },
            {  0.90f, 0.67f },
            {  0.96f, 0.65f }
        };
    }

    for (size_t j = 0; j < profile.size(); j++) {
        for (int i = 0; i <= segments; i++) {

            float angle =
                2.0f * PI * i / segments;

            float x =
                profile[j].radius * cosf(angle);

            float z =
                profile[j].radius * sinf(angle);

            vertices.push_back(x);
            vertices.push_back(profile[j].y);
            vertices.push_back(z);
        }
    }

    for (size_t j = 0; j + 1 < profile.size(); j++) {
        for (int i = 0; i < segments; i++) {

            GLushort a =
                static_cast<GLushort>(
                    j * (segments + 1) + i
                );

            GLushort b =
                static_cast<GLushort>(
                    a + segments + 1
                );

            indices.push_back(a);
            indices.push_back(b);
            indices.push_back(a + 1);

            indices.push_back(a + 1);
            indices.push_back(b);
            indices.push_back(b + 1);
        }
    }

    indexCount =
        static_cast<GLsizei>(indices.size());

    if (vertexBuffer == 0) {
        glGenBuffers(1, &vertexBuffer);
    }

    if (indexBuffer == 0) {
        glGenBuffers(1, &indexBuffer);
    }

    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(GLfloat),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        indexBuffer
    );

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(GLushort),
        indices.data(),
        GL_STATIC_DRAW
    );
}

void BottleRenderer::render() {
    glClearColor(
        0.035f,
        0.045f,
        0.075f,
        1.0f
    );

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    if (program == 0 || indexCount == 0) {
        return;
    }

    float projection[16];
    float model[16];
    float rotation[16];
    float translation[16];
    float temporary[16];
    float mvp[16];

    float aspect =
        static_cast<float>(screenWidth) /
        static_cast<float>(screenHeight);

    perspective(
        projection,
        45.0f * PI / 180.0f,
        aspect,
        0.1f,
        10.0f
    );

    float rx = rotationX * PI / 180.0f;
    float ry = rotationY * PI / 180.0f;

    float cx = cosf(rx);
    float sx = sinf(rx);
    float cy = cosf(ry);
    float sy = sinf(ry);

    identity(rotation);

    rotation[0] = cy;
    rotation[2] = -sy;

    rotation[5] = cx;
    rotation[6] = sx;

    rotation[8] = sy;
    rotation[9] = -sx;
    rotation[10] = cx;

    identity(translation);
    translation[14] = -3.2f;

    multiply(temporary, translation, rotation);
    multiply(model, temporary, model);
    multiply(mvp, projection, temporary);

    glUseProgram(program);

    glUniformMatrix4fv(
        matrixLocation,
        1,
        GL_FALSE,
        mvp
    );

    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        indexBuffer
    );

    glEnableVertexAttribArray(positionLocation);

    glVertexAttribPointer(
        positionLocation,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(GLfloat),
        nullptr
    );

    // Transparencia del vidrio.
    glDepthMask(GL_FALSE);

    glDrawElements(
        GL_TRIANGLES,
        indexCount,
        GL_UNSIGNED_SHORT,
        nullptr
    );

    glDepthMask(GL_TRUE);

    glDisableVertexAttribArray(positionLocation);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
