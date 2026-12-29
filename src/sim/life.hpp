#pragma once
#include "physics.hpp"
#include "math.hpp"
#include <array>
#include <numbers>
#include <string_view>
#include <random>

namespace sim
{
namespace GeneId
{
enum Type : size_t
{
    COLOR_RED,
    COLOR_GREEN,
    COLOR_BLUE,
    EYE_HUE_OFFSET,
    SIZE_RATIO,
    DIET,
    COUNT
};
} // namespace GeneId

struct GeneMeta
{
    std::string_view name;
    Vector2 range_map = { 0.0f, 1.0f };
};

constexpr std::array<GeneMeta, GeneId::COUNT> GENE_METADATA = { {
    { "Red" },
    { "Green" },
    { "Blue" },
    { "Eye hue offset",{ 0.0f, 2 * std::numbers::pi } },
    { "Size ratio",{ 1.0f, 100.0f } },
    { "Diet" }
} };

struct Genome
{
    std::array<float, GeneId::COUNT> values{};

    Genome();

    float& operator[] (GeneId::Type id) { return values[id]; }
    float operator[] (GeneId::Type id) const { return values[id]; }

    float getScaled(GeneId::Type id) const;

    template <typename RNG>
    static Genome random(RNG& rng)
    {
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        Genome g;
        for (float& v : g.values)
            v = dist(rng);
        return g;
    }
};

struct Phenotype
{
    Vector3 body_color;
    Vector3 shell_color;
    Vector3 eye_color;
    float radius;
};

struct Organism
{
    Genome genome;
    Phenotype phenotype;
    Body body;

    Organism(Vector2 pos, Genome genome);

    void updatePhenotype();
};
} // namespace sim
