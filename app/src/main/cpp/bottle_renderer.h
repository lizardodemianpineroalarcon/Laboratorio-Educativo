#ifndef BOTTLE_RENDERER_H
#define BOTTLE_RENDERER_H

#include <GLES2/gl2.h>
#include <vector>

enum BottleType {
    TEST_TUBE = 0,
    ERLENMEYER = 1,
    BEAKER = 2
};

class BottleRenderer {
public:
    BottleRenderer();

    void initialize();
    void resize(int width, int height);
    void render();

    void rotate(float deltaX, float deltaY);
    void setBottleType(BottleType type);

private:
    void createBottleMesh();
    void createShader();

    float rotationX;
    float rotationY;

    int screenWidth;
    int screenHeight;

    BottleType bottleType;

    GLuint program;
    GLuint vertexBuffer;
    GLuint indexBuffer;

    GLint positionLocation;
    GLint matrixLocation;

    GLsizei indexCount;

    std::vector<GLfloat> vertices;
    std::vector<GLushort> indices;
};

#endif
