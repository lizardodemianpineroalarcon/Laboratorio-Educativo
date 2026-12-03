#include "substance_renderer.h"

SubstanceRenderer::SubstanceRenderer()
    : current{
        0.3f,
        0.7f,
        1.0f,
        0.75f,
        LIQUID
    } {
}

void SubstanceRenderer::setSubstance(
    const SubstanceVisual& substance
) {
    current.red = substance.red;
    current.green = substance.green;
    current.blue = substance.blue;
    current.alpha = substance.alpha;
    current.type = substance.type;
}

SubstanceVisual SubstanceRenderer::getSubstance() const {
    return current;
}
