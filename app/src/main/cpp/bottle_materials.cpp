#include "bottle_materials.h"

BottleMaterial BottleMaterials::getGlass() {
    return {
        0.72f,
        0.88f,
        1.0f,
        0.16f,
        0.35f,
        0.45f
    };
}

BottleMaterial BottleMaterials::getHighlight() {
    return {
        0.92f,
        0.98f,
        1.0f,
        0.75f,
        1.0f,
        0.9f
    };
}
