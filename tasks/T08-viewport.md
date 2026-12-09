# T08: Viewport
**Goal:** world<->screen math, zoom at cursor, pan, fit.
**Depends on:** T00.
**Files:** create `core/Viewport.h/.cpp`, `tests/test_viewport.cpp`.
**Contract:**
```cpp
class Viewport {
 public:
  void setViewSize(double w, double h);
  Vec2 worldToScreen(const Vec2&) const;  Vec2 screenToWorld(const Vec2&) const;
  void zoomAt(const Vec2& screenPoint, double factor);   // clamps scale to [0.001, 10000]
  void panBy(const Vec2& screenDelta);                   // content follows the mouse
  void fitTo(const BoundingBox&, double marginPx = 20);  // empty box: reset to scale 1 at origin
  double scale() const; Vec2 offset() const;             // offset = world point at the bottom-left of the view
};
```
Formulas in `docs/SPEC.md` (Coordinates). Default scale 1, offset (0,0), view size 800x600.
**Tests first** (`[viewport]`): round trip `screenToWorld(worldToScreen(p)) == p`; Y axis flip (higher world y = smaller screen y); zoomAt keeps the world point under the cursor fixed; zoom clamping at both limits; panBy by (+10,0) moves content +10px right; fitTo makes box fully visible and centered; fitTo empty box does not produce NaN.
**Done when:** `check.sh` passes.
**Out of scope:** rotation, animation.
