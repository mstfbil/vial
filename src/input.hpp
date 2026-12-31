#pragma once
#include "raylib-cpp.hpp"
#include "sim/math.hpp"
#include "sim/world.hpp"

namespace input
{
class InputHandler
{
private:
    raylib::Vector2 press_pos;
public:
    void update(raylib::Camera2D& camera, sim::World& world);
    int selected_organism_index = -1;
};

} // namespace input
