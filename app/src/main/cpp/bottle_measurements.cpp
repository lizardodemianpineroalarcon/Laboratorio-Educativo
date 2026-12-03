#include "bottle_measurements.h"

#include <algorithm>

std::vector<MeasurementMark>
BottleMeasurements::getBeakerMarks() {
    return {
        {0.00f, 0},
        {0.10f, 50},
        {0.20f, 100},
        {0.30f, 150},
        {0.40f, 200},
        {0.50f, 250},
        {0.60f, 300},
        {0.70f, 350},
        {0.80f, 400},
        {0.90f, 450},
        {1.00f, 500}
    };
}

float BottleMeasurements::calculateFillHeight(
    float amount,
    float capacity
) {
    if (capacity <= 0.0f) return 0.0f;

    float ratio = amount / capacity;

    return std::max(
        0.0f,
        std::min(1.0f, ratio)
    );
}
