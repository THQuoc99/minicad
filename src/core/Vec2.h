#pragma once
#include <cmath>

namespace minicad {

// 2D point/vector in WORLD space (Y up). Plain value type.
struct Vec2 {
    double x{0.0};
    double y{0.0};

    constexpr Vec2() = default;
    constexpr Vec2(double x_, double y_) : x(x_), y(y_) {}

    constexpr Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    constexpr Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    constexpr Vec2 operator-() const { return {-x, -y}; }
    constexpr Vec2 operator*(double s) const { return {x * s, y * s}; }
    constexpr double dot(const Vec2& o) const { return x * o.x + y * o.y; }
    double length() const { return std::hypot(x, y); }
    double distanceTo(const Vec2& o) const { return (*this - o).length(); }
};

constexpr bool operator==(const Vec2& a, const Vec2& b) { return a.x == b.x && a.y == b.y; }
constexpr bool operator!=(const Vec2& a, const Vec2& b) { return !(a == b); }

}  // namespace minicad
