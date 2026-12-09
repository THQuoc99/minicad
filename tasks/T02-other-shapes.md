# T02: Circle, Rect, Polyline
**Goal:** the remaining three shapes.
**Depends on:** T01.
**Files:** create `core/Circle.*`, `core/Rect.*`, `core/Polyline.*`, `tests/test_circle.cpp`, `test_rect.cpp`, `test_polyline.cpp`.
**Contract:**
- `Circle(Vec2 center, double radius)`; hit-test is outline only: `abs(dist(p,center)-r) <= tol`. BBox = center +/- radius.
- `Rect(Vec2 p1, Vec2 p2)`: normalize so `min`/`max` corners are stored (accept any two opposite corners). Hit-test = distance to any of 4 edges <= tol (inside the rect but far from edges is NOT a hit). `corners()` helper returns the 4 corners.
- `Polyline(std::vector<Vec2> points, bool closed=false)`; hit-test against every segment, plus the closing segment when `closed`. BBox covers all points. Empty or 1-point polyline: bbox is the point/empty, hitTest false (or near that point), no crash.
**Tests first** (`[shapes]`): per shape: bbox, hit inside/outside tolerance, translate, clone independence, accept dispatch. Extra: Rect given corners in reversed order equals normal order; closed vs open polyline closing-edge hit; polyline with 0 and 1 points.
**Done when:** `check.sh` passes.
**Out of scope:** Document, rendering, polyline editing.
