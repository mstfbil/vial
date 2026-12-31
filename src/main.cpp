#include "raylib-cpp.hpp"
#include "sim/world.hpp"
#include "sim/life.hpp"
#include "render/renderer.hpp"
#include "input.hpp"
#include <algorithm>
#include <numbers>
#include <random>
#include <cmath>

int main()
{
    std::random_device rd;
    std::mt19937 rng(rd());

    raylib::Window window(1280, 720, "vial", FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_HIGHDPI);
    window.SetTargetFPS(60);

    raylib::Vector2 dpi = window.GetScaleDPI();
    raylib::Mouse::SetScale(dpi);

    raylib::Camera2D camera(window.GetSize() / 2.0f * dpi, { 0.0f, 0.0f }, 0.0f, 1.0f);
    camera.zoom = 0.05f;

    sim::World world;

    // random spawn
    std::uniform_real_distribution<float> uniform01(0.0f, 1.0f);
    std::uniform_real_distribution<float> angle_dist(0.0f, 2 * std::numbers::pi_v<float>);

    const float conc = 4.0f;
    const float norm = 1.0f - std::exp(-conc);

    for (size_t i = 0; i < 5000; i++)
    {
        float u = uniform01(rng);
        float r = world.settings.dish_radius * std::sqrt(-std::log(1.0f - u * norm) / conc);
        float t = angle_dist(rng);

        float x = std::cos(t) * r;
        float y = std::sin(t) * r;
        world.organisms.push_back(sim::Organism({ x, y }, sim::Genome::random(rng)));
    }

    input::InputHandler input_handler;
    render::Renderer renderer;

    while (!window.ShouldClose())
    {
        world.update();
        input_handler.update(camera, world);
        renderer.draw(world, window, camera);
    }

    return 0;
}
