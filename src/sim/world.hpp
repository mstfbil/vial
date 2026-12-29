#pragma once
#include "life.hpp"
#include <vector>

namespace sim
{
struct WorldSettings
{
    float dish_radius = 90000.0f;
};

class World
{
public:
    WorldSettings settings;
    std::vector<sim::Organism> organisms;
};
} // namespace sim