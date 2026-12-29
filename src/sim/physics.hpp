#pragma once
#include "math.hpp"

namespace sim
{
struct Body
{
    Vector2 pos;
    Vector2 vel;
    float angle = 0.0f;
    float angular_vel = 0.0f;
};

class SpatialGrid
{
public:
    float cell_size;
    int cols;
    int rows;

    SpatialGrid(float dish_radius, float c);
};
} // namespace sim
