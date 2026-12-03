#ifndef BOTTLE_MATERIALS_H
#define BOTTLE_MATERIALS_H

struct BottleMaterial {
    float red;
    float green;
    float blue;
    float alpha;

    float edgeBrightness;
    float reflectionStrength;
};

class BottleMaterials {
public:
    static BottleMaterial getGlass();
    static BottleMaterial getHighlight();
};

#endif
