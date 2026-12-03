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
    void setBottleType(int type);

private:
    void createShader();
    void createMesh();

    GLuint program;

    GLint positionLocation;
    GLint colorLocation;
    GLint matrixLocation;

    int width;
    int height;
    int type;

    float rotationX;
    float rotationY;

    std::vector<GLfloat> vertices;
};

#endif
