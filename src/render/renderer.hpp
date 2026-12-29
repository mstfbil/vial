#pragma once
#include "../sim/world.hpp"
#include "raylib-cpp.hpp"

namespace render
{
struct RenderSettings
{
    const int ui_margin = 32;
    const float shell_mul = 1.1;
};

class Renderer
{
public:
    RenderSettings settings;
    void draw(const sim::World& world, raylib::Window& window, raylib::Camera2D camera);
};
} // namespace render
