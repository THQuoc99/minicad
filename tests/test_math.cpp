#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "core/BoundingBox.h"
#include "core/Geometry.h"
#include "core/Vec2.h"

using namespace minicad;
using Catch::Matchers::WithinAbs;

TEST_CASE("Vec2 arithmetic", "[math]") {
    Vec2 a{1, 2}, b{3, 5};
    REQUIRE(a + b == Vec2{4, 7});
    REQUIRE(b - a == Vec2{2, 3});
    REQUIRE(-a == Vec2{-1, -2});
    REQUIRE(a * 2.0 == Vec2{2, 4});
    REQUIRE_THAT(Vec2(3, 4).length(), WithinAbs(5.0, 1e-12));
    REQUIRE_THAT(a.distanceTo(b), WithinAbs(std::hypot(2, 3), 1e-12));
}

TEST_CASE("BoundingBox starts empty and expands", "[math][bbox]") {
    BoundingBox box;
    REQUIRE(box.isEmpty());
    REQUIRE_FALSE(box.contains({0, 0}));
    box.expand(Vec2{1, 1});
    box.expand(Vec2{-2, 4});
    REQUIRE_FALSE(box.isEmpty());
    REQUIRE(box.min == Vec2{-2, 1});
    REQUIRE(box.max == Vec2{1, 4});
}

TEST_CASE("BoundingBox contains with tolerance", "[math][bbox]") {
    BoundingBox box;
    box.expand(Vec2{0, 0});
    box.expand(Vec2{10, 10});
    REQUIRE(box.contains({5, 5}));
    REQUIRE_FALSE(box.contains({11, 5}));
    REQUIRE(box.contains({11, 5}, 1.0));
}

TEST_CASE("BoundingBox intersects", "[math][bbox]") {
    BoundingBox a, b, c;
    a.expand(Vec2{0, 0});  a.expand(Vec2{10, 10});
    b.expand(Vec2{5, 5});  b.expand(Vec2{15, 15});
    c.expand(Vec2{20, 20}); c.expand(Vec2{30, 30});
    REQUIRE(a.intersects(b));
    REQUIRE_FALSE(a.intersects(c));
    REQUIRE_FALSE(a.intersects(BoundingBox{}));
}

TEST_CASE("distancePointToSegment", "[math][geometry]") {
    const Vec2 a{0, 0}, b{10, 0};
    REQUIRE_THAT(distancePointToSegment({5, 3}, a, b), WithinAbs(3.0, 1e-12));   // perpendicular
    REQUIRE_THAT(distancePointToSegment({-3, 4}, a, b), WithinAbs(5.0, 1e-12));  // beyond end a
    REQUIRE_THAT(distancePointToSegment({13, 4}, a, b), WithinAbs(5.0, 1e-12));  // beyond end b
    REQUIRE_THAT(distancePointToSegment({3, 4}, a, a), WithinAbs(5.0, 1e-12));   // degenerate
}
