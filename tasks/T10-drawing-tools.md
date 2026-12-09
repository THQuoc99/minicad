# T10: Drawing tools
**Goal:** Line, Circle, Rect, Polyline tools as Qt-free state machines, wired into the canvas.
**Depends on:** T04, T09.
**Files:** create `core/tools/Tool.h` (also defines `ToolContext`, `MouseButton`, `Key`), `core/tools/LineTool.*`, `CircleTool.*`, `RectTool.*`, `PolylineTool.*`, `tests/test_tools_draw.cpp`; modify `ui/CanvasWidget.*`, `ui/MainWindow.*` (toolbar with checkable actions).
**Contract:** interface in `docs/ARCHITECTURE.md`; behaviors in `docs/SPEC.md` (Tool behavior). Completing a shape pushes `AddShapeCommand`. Degenerate results (zero length, zero radius, zero-size rect, <2 polyline points) are discarded without a command. `preview()` returns the in-progress shape or nullptr. `cancel()` and `Key::Escape` reset the tool. Canvas forwards mouse events (converted via `Viewport`) to the active tool and draws `preview()` in a highlight style; middle button never reaches the tool (it pans).
**Tests first** (`[tools]`): for each tool, simulate events on a real `Document`+`CommandStack` and assert: shape created with expected geometry; one undo step per shape; preview present mid-gesture and null after; Esc cancels with no command; degenerate input creates nothing; polyline finishes on Enter and on right-click, needs >= 2 points.
**Done when:** `check.sh` passes; shapes can be drawn by hand in the GUI.
**Out of scope:** selection, snapping.
