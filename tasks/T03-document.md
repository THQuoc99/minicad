# T03: Document
**Goal:** the container that owns shapes.
**Depends on:** T02.
**Files:** create `core/Document.h`, `core/Document.cpp`, `tests/test_document.cpp`.
**Contract:** exactly the `Document` interface in `docs/ARCHITECTURE.md`.
- `add` assigns `nextId_++` (starting at 1), appends, sets dirty, returns the id. `insertAt(index, shape)` keeps the shape's own id and must not collide; index > size clamps to end.
- `remove(id)` clears selection if it pointed at that id; returns nullptr if unknown.
- `hitTest(p, tol)` iterates from last to first and returns the first shape that hits (topmost).
- `extents()` is the union of all bounding boxes (empty box if no shapes).
- Ids are never reused after removal.
**Tests first** (`[document]`): unique increasing ids; remove returns the same object and the doc shrinks; insertAt restores original z-order and id; topmost-hit rule with two overlapping shapes; selection cleared on remove; extents union; clear empties and resets selection; dirty flag set by add/remove, cleared by setDirty(false); remove unknown id returns nullptr.
**Done when:** `check.sh` passes.
**Out of scope:** commands, signals/observers (UI simply calls `update()`).
