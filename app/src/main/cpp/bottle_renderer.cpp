#include "bottle_renderer.h"
#include <cmath>

static const float PI = 3.14159265f;

BottleRenderer::BottleRenderer()
    : program(0),
      positionLocation(-1),
      colorLocation(-1),
      width(1),
      height(1),
      type(TEST_TUBE),
      rotationX(0),
      rotationY(0) {
}

void BottleRenderer::initialize() {
    glEnable(GL_DEPTH_TEST);
    createShader();
    createMesh();
}

void BottleRenderer::resize(int w, int h) {
    width = w > 0 ? w : 1;
    height = h > 0 ? h : 1;
    glViewport(0, 0, width, height);
}

void BottleRenderer::rotate(float dx, float dy) {
    rotationY += dx * 0.01f;
    rotationX += dy * 0.01f;

    if (rotationX > 1.4f) rotationX = 1.4f;
    if (rotationX < -1.4f) rotationX = -1.4f;
}

void BottleRenderer::setBottleType(int value) {
    if (value < 0 || value > 2) return;
    type = value;
    createMesh();
}

void BottleRenderer::createShader() {
    const char* vs =
        "attribute vec3 aPosition;"
        "void main(){"
        "gl_Position=vec4(aPosition,1.0);"
        "}";

    const char* fs =
        "precision mediump float;"
        "uniform vec4 uColor;"
        "void main(){"
        "gl_FragColor=uColor;"
        "}";

    GLuint vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vs, nullptr);
    glCompileShader(vertex);

    GLuint fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fs, nullptr);
    glCompileShader(fragment);

    program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glBindAttribLocation(program, 0, "aPosition");
    glLinkProgram(program);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    positionLocation = 0;
    colorLocation = glGetUniformLocation(program, "uColor");
}

void BottleRenderer::createMesh() {
    vertices.clear();

    struct Point {
        float y;
        float radius;
    };

    std::vector<Point> profile;

    if (type == TEST_TUBE) {
        profile = {
            {-0.90f, 0.00f},
            {-0.85f, 0.15f},
            {-0.72f, 0.19f},
            { 0.82f, 0.19f},
            { 0.90f, 0.21f}
        };
    } else if (type == ERLENMEYER) {
        profile = {
            {-0.90f, 0.00f},
            {-0.85f, 0.35f},
            {-0.55f, 0.57f},
            {-0.20f, 0.55f},
            { 0.45f, 0.19f},
            { 0.85f, 0.19f},
            { 0.90f, 0.21f}
        };
    } else {
        profile = {
            {-0.90f, 0.00f},
            {-0.90f, 0.48f},
            {-0.82f, 0.52f},
            { 0.70f, 0.62f},
            { 0.83f, 0.65f},
            { 0.90f, 0.65f}
        };
    }

    const int segments = 48;

    for (size_t j = 0; j + 1 < profile.size(); j++) {
        for (int i = 0; i < segments; i++) {
            float a = 2.0f * PI * i / segments;
            float b = 2.0f * PI * (i + 1) / segments;

            float x1 = profile[j].radius * cosf(a);
            float z1 = profile[j].radius * sinf(a);
            float x2 = profile[j].radius * cosf(b);
            float z2 = profile[j].radius * sinf(b);

            float x3 = profile[j + 1].radius * cosf(a);
            float z3 = profile[j + 1].radius * sinf(a);
            float x4 = profile[j + 1].radius * cosf(b);
            float z4 = profile[j + 1].radius * sinf(b);

            float points[] = {
                x1, profile[j].y, z1,
                x2, profile[j].y, z2,
                x3, profile[j + 1].y, z3,

                x2, profile[j].y, z2,
                x4, profile[j + 1].y, z4,
                x3, profile[j + 1].y, z3
            };

            vertices.insert(
                vertices.end(),
                points,
                points + 18
            );
        }
    }
}

void BottleRenderer::render() {
    glClearColor(0.035f, 0.045f, 0.075f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (!program || vertices.empty()) return;

    glUseProgram(program);

    glUniform4f(
        colorLocation,
        0.72f, 0.88f, 1.0f, 0.32f
    );

    std::vector<GLfloat> transformed;
    transformed.reserve(vertices.size());

    float aspect = (float)width / (float)height;
    float scaleX = aspect > 1.0f ? 1.0f / aspect : 1.0f;
    float scaleY = aspect < 1.0f ? aspect : 1.0f;

    float cx = cosf(rotationX);
    float sx = sinf(rotationX);
    float cy = cosf(rotationY);
    float sy = sinf(rotationY);

    for (size_t i = 0; i < vertices.size(); i += 3) {
        float x = vertices[i];
        float y = vertices[i + 1];
        float z = vertices[i + 2];

        float x1 = x * cy - z * sy;
        float z1 = x * sy + z * cy;

        float y2 = y * cx - z1 * sx;
        float z2 = y * sx + z1 * cx;

        transformed.push_back(x1 * scaleX);
        transformed.push_back(y2 * scaleY);
        transformed.push_back(z2);
    }

    glEnableVertexAttribArray(positionLocation);

    glVertexAttribPointer(
        positionLocation,
        3,
        GL_FLOAT,
        GL_FALSE,
        0,
        transformed.data()
    );

    glDrawArrays(
        GL_TRIANGLES,
        0,
        (GLsizei)(transformed.size() / 3)
    );

    glDisableVertexAttribArray(positionLocation);
}
