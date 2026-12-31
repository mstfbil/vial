#include "life.hpp"
#include <random>
#include <algorithm>

namespace
{
sim::Vector3 shiftHue(sim::Vector3 rgb, float angle)
{
    const float cos_a = std::cos(angle);
    const float sin_a = std::sin(angle);

    const float k = 1.0f / std::sqrt(3.0f);
    const float dot = (rgb.x + rgb.y + rgb.z) * k;
    const sim::Vector3 cross = {
        k * (rgb.z - rgb.y),
        k * (rgb.x - rgb.z),
        k * (rgb.y - rgb.x)
    };

    sim::Vector3 rotated = (rgb * cos_a) + (cross * sin_a) + (k * dot * (1.0f - cos_a));
    return {
         std::clamp(rotated.x, 0.0f, 1.0f),
        std::clamp(rotated.y, 0.0f, 1.0f),
        std::clamp(rotated.z, 0.0f, 1.0f)
    };
}
}

namespace sim
{
Genome::Genome()
{
    values.fill(0.5f);
}

float Genome::getScaled(GeneId::Type id) const
{
    const Vector2 range = GENE_METADATA[id].range_map;
    return range.x + values[id] * (range.y - range.x);
}

Organism::Organism(sim::Vector2 pos, Genome genome)
{
    this->body.pos = pos;
    this->genome = genome;
    updatePhenotype();
}

void Organism::updatePhenotype()
{
    Vector3 base_color = {
        genome.getScaled(GeneId::COLOR_RED),
        genome.getScaled(GeneId::COLOR_GREEN),
        genome.getScaled(GeneId::COLOR_BLUE),
    };

    phenotype.body_color = base_color * 0.5f + 0.25f;
    phenotype.shell_color = base_color * 0.2f + 0.3f;
    phenotype.eye_color = shiftHue(base_color, genome.getScaled(GeneId::EYE_HUE_OFFSET)) * 0.2f + 0.6f;

    float base_radius = genome.getScaled(GeneId::SIZE_RATIO);
    phenotype.radius = base_radius;
}
} // namespace sim