#pragma once
#include "life.hpp"
#include "physics.hpp"
#include <vector>

namespace sim
{
struct WorldSettings
{
    float dish_radius = 90000.0f; // 90mm
};

class World
{
public:
    WorldSettings settings;

    std::vector<Organism> organisms;
    SpatialHashGrid organisms_grid{ 200.0f, 16384 };

    void update();
    int findOrganismAt(Vector2 pos, float mercy_radius = 0.0f) const;
};
} // namespace sim