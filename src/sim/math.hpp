#pragma once

namespace sim
{
struct Vector2
{
    float x = 0.0f;
    float y = 0.0f;
    Vector2 operator+(Vector2 o) const
    {
        return { x + o.x, y + o.y };
    }
    Vector2 operator+(float o) const
    {
        return { x + o, y + o };
    }
    Vector2 operator-(Vector2 o) const
    {
        return { x - o.x, y - o.y };
    }
    Vector2 operator-(float o) const
    {
        return { x - o, y - o };
    }
    Vector2 operator*(float s) const
    {
        return { x * s, y * s };
    }
    Vector2 operator/(float s) const
    {
        return { x / s, y / s };
    }
};
struct Vector3
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    Vector3 operator+(Vector3 o) const
    {
        return { x + o.x, y + o.y, z + o.z };
    }
    Vector3 operator+(float o) const
    {
        return { x + o, y + o, z + o };
    }
    Vector3 operator-(Vector3 o) const
    {
        return { x - o.x, y - o.y, z - o.z };
    }
    Vector3 operator-(float o) const
    {
        return { x - o, y - o, z - o };
    }
    Vector3 operator*(float s) const
    {
        return { x * s, y * s, z * s };
    }
    Vector3 operator/(float s) const
    {
        return { x / s, y / s, z / s };
    }
};
} // namespace sim