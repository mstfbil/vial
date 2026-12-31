#include "renderer.hpp"
#include "palette.hpp"
#include "../sim/world.hpp"
#include "../sim/math.hpp"
#include "raylib-cpp.hpp"
#include <numbers>
#include <iostream>

namespace render
{
raylib::Vector2 toRl(sim::Vector2 v)
{
    return { v.x, v.y };
}

raylib::Color toRl(sim::Vector3 v)
{
    return raylib::Color{
        static_cast<unsigned char>(v.x * 255.0f),
        static_cast<unsigned char>(v.y * 255.0f),
        static_cast<unsigned char>(v.z * 255.0f),
        255
    };
}

void drawDebugBanner(raylib::Window& window)
{
    raylib::Text debug_notice("DEBUG BUILD", 20.0f, raylib::Color::Red());
    debug_notice.SetSpacing(4.0f);
    debug_notice.Draw(window.GetWidth() - debug_notice.MeasureEx().x, 0);
}

void drawScaleBar(RenderSettings s, raylib::Window& window, raylib::Camera2D camera)
{
    const float bar_width_max = 150.0f;
    const float units_per_world_pixel = 1.0f;

    const int bar_thickness = 4;
    const int tick_height = 10;
    const raylib::Color bar_color = palette::LightFg;

    raylib::Vector2 window_size = window.GetSize();

    float world_units_max = bar_width_max / camera.zoom * units_per_world_pixel;

    float exponent = std::floor(std::log10(world_units_max));
    float magnitude = std::pow(10.0f, exponent);
    float residual = world_units_max / magnitude;

    float multiplier = 1.0f;
    if (residual >= 5.0f)
        multiplier = 5.0f;
    else if (residual >= 2.0f)
        multiplier = 2.0f;

    float world_units = magnitude * multiplier;
    int bar_width = static_cast<int>(std::round(world_units / units_per_world_pixel * camera.zoom));

    const char* label_text = nullptr;
    if (world_units >= 10000.0f)
        label_text = TextFormat("%.0f cm", world_units / 10000.0f);
    else if (world_units >= 1000.0f)
        label_text = TextFormat("%.0f mm", world_units / 1000.0f);
    else
        label_text = TextFormat("%.0f µm", world_units);
    raylib::Text label(label_text, 15.0f, bar_color);
    label.spacing = 4.0f;
    raylib::Vector2 label_size = label.MeasureEx();

    int x = window_size.x - s.ui_margin - bar_width;
    int y = window_size.y - s.ui_margin - bar_thickness;

    raylib::Rectangle(x, y, bar_width, bar_thickness).Draw(bar_color);
    raylib::Rectangle(x - bar_thickness, y - tick_height / 2 + bar_thickness / 2, bar_thickness, tick_height).Draw(bar_color);
    raylib::Rectangle(window_size.x - s.ui_margin, y - tick_height / 2 + bar_thickness / 2, bar_thickness, tick_height).Draw(bar_color);
    label.Draw(window_size.x - s.ui_margin - label_size.x, y - label_size.y * 1.5f);
}

enum LodLevel
{
    LOD_FULL,
    LOD_NO_EYES,
    LOD_NO_SHELL
};

void drawOrganism(RenderSettings s, sim::Organism org, LodLevel lod)
{
    raylib::Vector2 pos = toRl(org.body.pos);
    raylib::Color body_color = toRl(org.phenotype.body_color);

    float angle = org.body.angle;
    float radius = org.phenotype.radius;

    if (lod < LOD_NO_SHELL)
    {
        raylib::Color shell_color = toRl(org.phenotype.shell_color);
        pos.DrawCircle(radius * s.shell_mul, shell_color);
    }

    pos.DrawCircle(radius, body_color);

    if (lod < LOD_NO_EYES)
    {
        raylib::Color eye_color = toRl(org.phenotype.eye_color);
        float eye_radius_rel = radius * 0.5;
        float eye_radius = radius * 0.2;
        float eye_angle_offset = std::numbers::pi / 3;
        raylib::Vector2 eye_pos_left = {
            pos.x + std::cos(angle - eye_angle_offset) * eye_radius_rel,
            pos.y + std::sin(angle - eye_angle_offset) * eye_radius_rel
        };
        raylib::Vector2 eye_pos_right = {
            pos.x + std::cos(angle + eye_angle_offset) * eye_radius_rel,
            pos.y + std::sin(angle + eye_angle_offset) * eye_radius_rel
        };
        eye_pos_left.DrawCircle(eye_radius, eye_color);
        eye_pos_right.DrawCircle(eye_radius, eye_color);
    }
}

void Renderer::draw(const sim::World& world, raylib::Window& window, raylib::Camera2D camera)
{
    raylib::Vector2 top_left = camera.GetScreenToWorld({ 0.0f, 0.0f });
    raylib::Vector2 bottom_right = camera.GetScreenToWorld(window.GetSize() * window.GetScaleDPI());

    window.BeginDrawing();
    window.ClearBackground(palette::DarkBg);

    camera.BeginMode();

    // draw dish
    raylib::Vector2{ 0.0f, 0.0f }.DrawCircle(world.settings.dish_radius, palette::LightBg);
    DrawCircleLinesV({ 0.0f, 0.0f }, world.settings.dish_radius, palette::DarkFg);

    // draw organisms
    for (const auto& org : world.organisms)
    {
        const sim::Vector2 p = org.body.pos;
        const float rad = org.phenotype.radius * settings.shell_mul;

        if (p.x + rad < top_left.x || p.x - rad > bottom_right.x || p.y + rad < top_left.y || p.y - rad > bottom_right.y)
            continue;

        LodLevel lod = LOD_FULL;
        if (camera.zoom <= 0.02f)
            lod = LOD_NO_EYES;
        else if (camera.zoom <= 0.05f)
            lod = LOD_NO_SHELL;

        drawOrganism(settings, org, lod);
    }

    camera.EndMode();

    drawScaleBar(settings, window, camera);

    window.DrawFPS(settings.ui_margin, settings.ui_margin);

#ifdef DEBUG
    drawDebugBanner(window);
#endif

    window.EndDrawing();
}
} // namespace render