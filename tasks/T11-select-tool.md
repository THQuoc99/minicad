# T11: SelectTool: select, move, delete
**Goal:** pick, drag-move, delete shapes.
**Depends on:** T10.
**Files:** create `core/tools/SelectTool.*`, `tests/test_tools_select.cpp`; modify `ui/CanvasWidget.*` (default tool = Select).
**Contract:**
- Press on a hit shape -> `doc.select(id)`, remember start point. Press on empty -> `select(nullopt)`.
- While dragging, apply the live offset to the shape for feedback (translate by incremental delta) and remember the TOTAL delta. On release, if total delta != 0: revert the live offset, then push ONE `MoveShapeCommand(id, totalDelta)` (invariant 4). Zero movement pushes nothing.
- `Key::Delete` with a selection pushes `DeleteShapeCommand`. `cancel()`/Esc during a drag reverts the shape to its start position.
- Hit tolerance comes from `ToolContext::hitTolerance`.
**Tests first** (`[tools][select]`): click selects topmost of overlapping shapes; click empty clears; drag moves by exact total delta with exactly one undoable step; undo returns original geometry; zero-distance click pushes no command; Esc mid-drag restores; Delete removes and is undoable; Delete with no selection is a no-op.
**Done when:** `check.sh` passes.
**Out of scope:** multi-select, box select, resize handles.
