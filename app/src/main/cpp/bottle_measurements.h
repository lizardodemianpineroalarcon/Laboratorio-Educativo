#ifndef BOTTLE_MEASUREMENTS_H
#define BOTTLE_MEASUREMENTS_H

#include <vector>

struct MeasurementMark {
    float height;
    int milliliters;
};

class BottleMeasurements {
public:
    static std::vector<MeasurementMark> getBeakerMarks();
    static float calculateFillHeight(
        float amount,
        float capacity
    );
};

#endif
