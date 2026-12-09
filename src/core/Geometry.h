#pragma once
#include "core/Vec2.h"

namespace minicad {

// Shortest distance from point p to the SEGMENT ab (not the infinite line).
// Degenerate segment (a == b) falls back to distance to a.
double distancePointToSegment(const Vec2& p, const Vec2& a, const Vec2& b);

}  // namespace minicad
