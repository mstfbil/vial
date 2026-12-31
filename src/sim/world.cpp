#include "world.hpp"
#include <limits>

namespace sim
{
void World::update()
{
    organisms_grid.build(organisms, [](const Organism& o) {
        return o.body.pos;
        });
}

int World::findOrganismAt(Vector2 pos, float mercy_radius) const
{
    int best_i = -1;
    float best_dist_sq = std::numeric_limits<float>::max();

    organisms_grid.query(pos, [&](int i) {
        const Organism& org = organisms[i];
        const Vector2 delta = org.body.pos - pos;
        const float dist_sq = delta.x * delta.x + delta.y * delta.y;
        const float rad = org.phenotype.radius + mercy_radius;

        if (dist_sq <= rad * rad && dist_sq < best_dist_sq)
        {
            best_dist_sq = dist_sq;
            best_i = i;
        }
        });

    return best_i;
}
} // namespace sim
