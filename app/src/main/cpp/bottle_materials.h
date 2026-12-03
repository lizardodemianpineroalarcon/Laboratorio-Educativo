#ifndef BOTTLE_RENDERER_H
#define BOTTLE_RENDERER_H

#include <GLES2/gl2.h>
#include <vector>
#include <string>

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

    void setParticleSize(float size);
    void setHeating(bool enabled);

    void addSubstance(
        const std::string& category,
        const std::string& substance
    );

    void removeContent(float amount);

private:
    void createShader();
    void createMesh();
    void renderParticles(const float* mvp);

    GLuint program;

    GLint positionLocation;
    GLint colorLocation;
    GLint matrixLocation;
    GLint pointSizeLocation;

    int width;
    int height;
    int type;

    float rotationX;
    float rotationY;
    float particleSize;

    bool heating;

    std::vector<GLfloat> vertices;
    std::vector<std::string> substanceNames;
    std::vector<std::string> substanceCategories;
    std::vector<GLfloat> particleVertices;
};

#endif
