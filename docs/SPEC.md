# Product Spec (what the app does; the "how" is in ARCHITECTURE.md)

## MVP features
| ID | Feature | Task |
|----|---------|------|
| F1 | Draw Line, Circle, Rectangle, Polyline with the mouse | T10 |
| F2 | Zoom (wheel, centered on cursor, x1.15 per notch) and pan (middle drag) | T08, T09 |
| F3 | Select by click, move by drag, delete with Delete key | T11 |
| F4 | Undo/Redo (Ctrl+Z / Ctrl+Y) for add, delete, move | T04, T12 |
| F5 | Save/Open native JSON | T05, T12 |
| F6 | Import DXF subset: LINE, CIRCLE | T06, T12 |
| F7 | Status bar shows cursor world coordinates, 2 decimals | T09 |

## Non-goals
3D, text, dimensions, hatching, blocks, splines, arcs, plugins, scripting, networking, multi-document.

## Tool behavior
- Line: click start, click end (rubber band between). Circle: click center, click to set radius.
  Rect: click corner, click opposite corner. Polyline: click vertices, Right-click or Enter finishes (>=2 points), Esc cancels.
- Select: click picks topmost hit; click empty clears; drag moves; Delete removes.
- Esc always cancels the in-progress action. Middle-drag pans in every tool.

## Coordinates
World: Cartesian, Y up, double. Screen: Qt pixels, Y down. Conversion only in `Viewport`:
```
screen.x =  (world.x - offset.x) * scale
screen.y = -(world.y - offset.y) * scale + viewHeight
zoomAt(p, f): w = screenToWorld(p); scale = clamp(scale*f, 0.001, 10000); offset adjusted so screenToWorld(p) == w
```

## Hit-test rules (world units, `tol` given)
Line/Polyline segments: distance to segment <= tol. Circle: |dist(p,center) - r| <= tol (outline only).
Rect: distance to any of 4 edges <= tol. Closed polyline includes the closing segment.

## JSON format (version 1)
```json
{ "version": 1, "shapes": [
  {"type":"line","a":[0,0],"b":[100,50]},
  {"type":"circle","center":[50,50],"radius":25},
  {"type":"rect","p1":[10,10],"p2":[80,60]},
  {"type":"polyline","closed":false,"points":[[0,0],[10,20],[30,10]]} ] }
```
Missing/greater `version` -> error. Unknown shape type -> skipped with a warning. Write to temp file then rename.

## DXF subset
ASCII only. Read pairs of lines (group code, value) inside `ENTITIES`. LINE: 10,20 start; 11,21 end.
CIRCLE: 10,20 center; 40 radius. Everything else ignored. Accept CRLF and LF. Bad number -> warning, skip entity.
Result: `{ vector<unique_ptr<Shape>> shapes; vector<string> warnings; }`.

## Definition of done (whole project)
- [ ] Clean clone builds on Ubuntu with zero warnings; `check.sh` passes
- [ ] F1-F7 work by hand in the GUI
- [ ] `src/core` has no Qt/OS includes
- [ ] README with GIF, build steps, architecture; `docs/PORTING_NOTES.md` complete
- [ ] CI green; small meaningful commits
