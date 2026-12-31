#pragma once
#include "math.hpp"
#include <cstdint>
#include <algorithm>
#include <vector>

namespace sim
{
struct Body
{
    Vector2 pos;
    Vector2 vel;
    float angle = 0.0f;
    float angular_vel = 0.0f;
};

class SpatialHashGrid
{
private:
    uint32_t bucket_count;
    std::vector<int> cell_counts;
    std::vector<int> cell_offsets;
    std::vector<int> entries;
public:
    float cell_size;
    SpatialHashGrid(float cell_size, uint32_t bucket_count = 4096);

    uint32_t hashCell(int x, int y) const;
    int worldToCell(float p) const;

    template <typename T, typename PosFn>
    void build(const std::vector<T>& items, PosFn&& get_pos)
    {
        std::fill(cell_counts.begin(), cell_counts.end(), 0);
        entries.resize(items.size());

        for (const auto& item : items)
        {
            Vector2 pos = get_pos(item);
            cell_counts[hashCell(worldToCell(pos.x), worldToCell(pos.y))]++;
        }

        int sum = 0;
        for (uint32_t i = 0; i < bucket_count; ++i)
        {
            cell_offsets[i] = sum;
            sum += cell_counts[i];
            cell_counts[i] = 0; // clear it while we're at it
        }
        cell_offsets[bucket_count] = sum;

        for (int i = 0; i < static_cast<int>(items.size()); ++i)
        {
            Vector2 pos = get_pos(items[i]);
            uint32_t h = hashCell(worldToCell(pos.x), worldToCell(pos.y));
            entries[cell_offsets[h] + cell_counts[h]++] = i;
        }
    }

    template <typename CallbackFn>
    void query(Vector2 pos, CallbackFn&& callback) const
    {
        int x = worldToCell(pos.x);
        int y = worldToCell(pos.y);

        for (int oy = y - 1; oy <= y + 1; ++oy)
        {
            for (int ox = x - 1; ox <= x + 1; ++ox)
            {
                uint32_t h = hashCell(ox, oy);
                for (int i = cell_offsets[h]; i < cell_offsets[h + 1]; ++i)
                {
                    callback(entries[i]);
                }
            }
        }
    }
};
} // namespace sim
