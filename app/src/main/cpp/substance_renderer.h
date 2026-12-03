#ifndef SUBSTANCE_RENDERER_H
#define SUBSTANCE_RENDERER_H

#include <GLES2/gl2.h>

enum SubstanceType {
    LIQUID = 0,
    GAS = 1,
    POWDER = 2
};

struct SubstanceVisual {
    float red;
    float green;
    float blue;
    float alpha;
    SubstanceType type;
};

class SubstanceRenderer {
public:
    SubstanceRenderer();

    void setSubstance(const SubstanceVisual& substance);
    SubstanceVisual getSubstance() const;

private:
    SubstanceVisual current;
};

#endif
