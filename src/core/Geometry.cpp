#include "core/Geometry.h"

#include <algorithm>

namespace minicad {

double distancePointToSegment(const Vec2& p, const Vec2& a, const Vec2& b) {
    const Vec2 ab = b - a;
    const double len2 = ab.dot(ab);
    if (len2 == 0.0) return p.distanceTo(a);
    const double t = std::clamp((p - a).dot(ab) / len2, 0.0, 1.0);
    return p.distanceTo(a + ab * t);
}

}  // namespace minicad
