#pragma once
#include <math.h>


namespace SMath {
	inline float euclidean_distance(float x, float y) {
		return sqrtf((x * x) + (y * y));
	}

	inline float GetDistanceCoordsBetween(float x1, float y1, float x2, float y2)
	{
		return sqrtf(((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
	}
};
