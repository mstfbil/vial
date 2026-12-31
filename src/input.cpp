#include "input.hpp"
#include "raylib-cpp.hpp"
#include "sim/math.hpp"
#include "sim/world.hpp"
#include <cmath>

namespace input
{
void InputHandler::update(raylib::Camera2D& camera, sim::World& world)
{
    if (raylib::Mouse::IsButtonPressed(MOUSE_BUTTON_LEFT))
    {
        press_pos = raylib::Mouse::GetPosition();
    }

    if (raylib::Mouse::IsButtonReleased(MOUSE_BUTTON_LEFT))
    {
        raylib::Vector2 release_pos = raylib::Mouse::GetPosition();
        float drag_dist = std::hypot(
            release_pos.x - press_pos.x,
            release_pos.y - press_pos.y
        );

        if (drag_dist < 5.0f)
        {
            raylib::Vector2 world_pos = camera.GetScreenToWorld(release_pos);
            sim::Vector2 pos = { world_pos.x, world_pos.y };
            float pick_halo = std::min(10.0f / camera.zoom, 150.0f);
            selected_organism_index = world.findOrganismAt(pos, pick_halo);
        }
    }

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
    }
}
} // namespace input
