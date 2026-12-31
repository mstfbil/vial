#include "physics.hpp"
#include <cmath>

namespace sim
{
SpatialHashGrid::SpatialHashGrid(float cell_size, uint32_t bucket_count)
{
    this->cell_size = cell_size;
    this->bucket_count = bucket_count;

    cell_counts.resize(bucket_count, 0);
    cell_offsets.resize(bucket_count + 1, 0);
}

uint32_t SpatialHashGrid::hashCell(int x, int y) const
{
    uint32_t h = (static_cast<uint32_t>(x) * 73856093u) ^ (static_cast<uint32_t>(y) * 19349663u);
    return h & (bucket_count - 1);
}


int SpatialHashGrid::worldToCell(float p) const
{
    return static_cast<int>(std::floor(p / cell_size));
}
} // namespace sim
