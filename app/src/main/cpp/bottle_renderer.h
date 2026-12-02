#ifndef BOTTLE_RENDERER_H
#define BOTTLE_RENDERER_H

class BottleRenderer {
public:
    BottleRenderer();

    void initialize();
    void resize(int width, int height);
    void render();

    void rotate(float deltaX, float deltaY);
    void setLiquidColor(float r, float g, float b);

private:
    float rotationX;
    float rotationY;

    float liquidR;
    float liquidG;
    float liquidB;

    int screenWidth;
    int screenHeight;
};

#endif
