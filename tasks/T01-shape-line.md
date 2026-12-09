# T01: Shape base, ShapeVisitor, Line
**Goal:** the abstract `Shape` and the first concrete shape.
**Depends on:** T00.
**Files:** create `core/Shape.h`, `core/ShapeVisitor.h`, `core/Line.h`, `core/Line.cpp`, `tests/test_line.cpp`.
**Contract:** exactly the `Shape` interface in `docs/ARCHITECTURE.md`. `ShapeVisitor` forward-declares all four shape classes and has pure virtual `visit(const X&)` for each (Circle/Rect/Polyline visits exist now; their classes arrive in T02, so forward declarations are enough).
`Line`: public `Vec2 a, b` plus constructor `Line(Vec2 a, Vec2 b)`. `type()` returns `"line"`. Copy constructor protected in `Shape`; `clone()` copies the id.
**Tests first** (`[shapes][line]`): boundingBox covers both endpoints regardless of order; hitTest true within tolerance, false outside, true near endpoints; hitTest on a degenerate line (a==b); translate moves both points; clone is independent (mutating the clone does not change the original) and keeps the id; `accept` calls `visit(const Line&)` on a test visitor.
**Done when:** `check.sh` passes; tests above exist and pass.
**Out of scope:** other shapes, Document, rendering.
