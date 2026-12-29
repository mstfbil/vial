#include "raylib-cpp.hpp"
#include "sim/world.hpp"
#include "sim/life.hpp"
#include "render/renderer.hpp"
#include <algorithm>
#include <numbers>
#include <random>
#include <iostream>

void update_camera(raylib::Camera2D& camera)
{
    if (raylib::Mouse::IsButtonDown(MOUSE_BUTTON_LEFT))
    {
        raylib::Vector2 delta = raylib::Mouse::GetDelta();
        delta /= camera.zoom;
        camera.target.x -= delta.x;
        camera.target.y -= delta.y;
    }

    float wheel = raylib::Mouse::GetWheelMove();
    if (wheel != 0.0f)
    {
        raylib::Vector2 mouse_pos = raylib::Mouse::GetPosition();
        raylib::Vector2 mouse_world_before = camera.GetScreenToWorld(mouse_pos);
        camera.offset = mouse_pos;
        camera.target = mouse_world_before;

        const float zoom_factor = 1.08f;
        camera.zoom *= (wheel > 0.0f) ? zoom_factor : (1.0f / zoom_factor);
        camera.zoom = std::clamp(camera.zoom, 0.005f, 100.0f);

        std::cout << camera.zoom << "\n";
    }
}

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

    render::Renderer renderer;

    while (!window.ShouldClose())
    {
        update_camera(camera);
        renderer.draw(world, window, camera);
    }

    return 0;
}
