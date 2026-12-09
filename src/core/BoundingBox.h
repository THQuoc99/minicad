#pragma once
#include <algorithm>
#include <limits>

#include "core/Vec2.h"

namespace minicad {

// Axis-aligned box in world space. Default-constructed box is EMPTY (contains nothing).
struct BoundingBox {
    Vec2 min{std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity()};
    Vec2 max{-std::numeric_limits<double>::infinity(), -std::numeric_limits<double>::infinity()};

    bool isEmpty() const { return min.x > max.x || min.y > max.y; }

    void expand(const Vec2& p) {
        min = {std::min(min.x, p.x), std::min(min.y, p.y)};
        max = {std::max(max.x, p.x), std::max(max.y, p.y)};
    }
    void expand(const BoundingBox& o) {
        if (o.isEmpty()) return;
        expand(o.min);
        expand(o.max);
    }
    // `tol` grows the box on all sides before testing.
    bool contains(const Vec2& p, double tol = 0.0) const {
        if (isEmpty()) return false;
        return p.x >= min.x - tol && p.x <= max.x + tol && p.y >= min.y - tol &&
               p.y <= max.y + tol;
    }
    bool intersects(const BoundingBox& o) const {
        if (isEmpty() || o.isEmpty()) return false;
        return min.x <= o.max.x && max.x >= o.min.x && min.y <= o.max.y && max.y >= o.min.y;
    }
};

}  // namespace minicad
