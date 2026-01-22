#pragma once
#include <math.h>
#include "../game/memorysa.hpp"

namespace maths {
    const float DistanceToPoint(Vector3 TwoPoint, Vector3 ourPos) noexcept
    {
        return sqrtf(powf(TwoPoint.x - ourPos.x, 2.0f) + powf(TwoPoint.y - ourPos.y, 2.0f));
    }

    float GetDistanceCoordsBetween(float x1,float y1,float x2, float y2)
    {
        return sqrtf(((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
    }
};
