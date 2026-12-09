# MiniCAD: Project Specification (single-file edition)

> Auto-assembled from the repository files so it always matches the codebase.
> Sources: docs/SPEC.md, docs/ARCHITECTURE.md, docs/DECISIONS.md, tasks/*.md, CLAUDE.md.
> If this file and the repo ever disagree, **the repo wins**.

## Contents
1. AI working contract (CLAUDE.md)
2. Product spec (docs/SPEC.md)
3. Architecture (docs/ARCHITECTURE.md)
4. Decisions (docs/DECISIONS.md)
5. Task queue T01-T15 (tasks/)

---

# Part 1: AI working contract



> Read this file first, every session. It is short on purpose.
> (`AGENTS.md` is a copy of this file for tools that look for that name.)

## What this is
A 2D CAD editor. C++17, Qt 6 Widgets, CMake, Linux-first, still compilable on Windows.
It is a 2-day portfolio project for a C/C++ intern job that ports a CAD app from Windows to Linux.
Product spec: `docs/SPEC.md`. Architecture: `docs/ARCHITECTURE.md`. Why decisions were made: `docs/DECISIONS.md`.

## Session protocol (follow exactly)
1. Open `STATUS.md`, find **Next task**.
2. Read `tasks/Txx-*.md` completely, and the `README.md` of every module folder you will touch.
3. Write or extend tests first in `tests/`. They must fail for the right reason.
4. Implement the minimum code that makes them pass. Stay inside the task's "Files" list.
5. Run `./scripts/check.sh`. Repeat until it prints `CHECK PASSED`.
6. Update `STATUS.md` (mark task done, add notes, set the next task).
7. Commit with message `Txx: <imperative summary>`.

Never begin a second task while the first has not passed `check.sh`.
If a task is ambiguous, pick the simplest reading, write the assumption in `STATUS.md`, and continue.

## Commands
```
./scripts/check.sh          # build + all tests + architecture rules. The single source of truth.
./scripts/build.sh          # configure + build only
./scripts/test.sh [filter]  # run tests, optional Catch2 filter e.g. "[shapes]"
./scripts/run.sh            # launch the GUI (needs Qt + a display)
```
Headless machines: GUI tests use `QT_QPA_PLATFORM=offscreen` (already set by the scripts).

## Architecture in 6 lines
1. `src/core/` is pure C++17: geometry, shapes, document, commands, viewport math, file I/O, tool state machines. **No Qt, no OS headers.**
2. `src/ui/` is a thin Qt shell: it translates Qt events to core calls and draws core shapes with QPainter.
3. `src/platform/` holds all OS-specific code behind `Platform.h`.
4. Every user action becomes a `Command` executed through `CommandStack` (this is what gives undo/redo).
5. Tools (`LineTool`, `SelectTool`, ...) are Qt-free state machines in `core/tools/`, so they are unit-testable.
6. Dependency direction: `ui -> core`, `platform -> (nothing)`, `core -> (nothing)`. Never reverse it.

## Hard rules (enforced where marked)
- R1 No `Q*` types, `<windows.h>`, or `<unistd.h>` in `src/core`. *(enforced by `scripts/arch_check.sh`)*
- R2 Ownership: `std::unique_ptr` owns, references/raw pointers only observe. No bare `new`/`delete`. *(enforced)*
- R3 One class per `.h/.cpp` pair. Files stay under 300 lines. *(warned by `arch_check.sh`)*
- R4 Every public behavior in `core` has a test in `tests/`.
- R5 No new third-party dependency unless `docs/DECISIONS.md` gets an entry first.
- R6 Do not implement anything outside the active task. Extra ideas go to the "Backlog" section in `STATUS.md`.
- R7 Compiler warnings are errors in `check.sh`. Code must be `-Wall -Wextra -Wpedantic` clean.
- R8 Use `double` and world coordinates (Y up) in core. Only `Viewport` converts to screen (Y down).

## Code map
| Need to change... | Look in |
|---|---|
| Math types, distance helpers | `src/core/Vec2.h`, `BoundingBox.h`, `Geometry.h` |
| A shape's geometry or hit-test | `src/core/<Shape>.h/.cpp` |
| Collection of shapes, selection | `src/core/Document.*` |
| Undo/redo | `src/core/Command.h`, `Commands.*`, `CommandStack.*` |
| World <-> screen | `src/core/Viewport.*` |
| Save/load, DXF | `src/core/io/` |
| Drawing/selecting behavior | `src/core/tools/` |
| Windows/Linux differences | `src/platform/` |
| Anything Qt | `src/ui/` |

## Style
`PascalCase` types, `camelCase` functions/variables, `trailing_` private members, `enum class`, `#pragma once`,
namespace `minicad`, includes as `#include "core/Vec2.h"` (root is `src/`). Comments explain *why*, not *what*.

## When stuck
Re-read the task's "Done when". Run `./scripts/test.sh` with a filter to isolate. Do not weaken a test to make it pass;
if a test is wrong, say so in `STATUS.md` and fix it deliberately.

---

# Part 2: Product spec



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

---

# Part 3: Architecture



## Layers and allowed dependencies
```
            +---------------------+
            |      src/ui (Qt)    |   thin shell: events in, pixels out
            +----------+----------+
                       | uses
            +----------v----------+        +--------------------+
            |      src/core       |        |   src/platform     |
            |  (pure C++17, no Qt)|        | (OS-specific code) |
            +---------------------+        +--------------------+
   core depends on nothing. platform depends on nothing. ui depends on core (+ platform).
```

## Runtime data flow for one user action (drawing a line)
```
QMouseEvent (ui/CanvasWidget)
  -> Viewport::screenToWorld()                       [core]  pixel -> world Vec2
  -> Tool::mousePress/Move/Release(ctx, world, btn)  [core/tools]  state machine
       on completion: ctx.stack.push(make_unique<AddShapeCommand>(shape), ctx.doc)
  -> CommandStack::push -> Command::execute(Document)  [core]  the only mutation path
  -> CanvasWidget::update() -> paintEvent
  -> Document::shapes() -> Shape::accept(PainterVisitor)  [ui]  world -> QPainter calls
```
Preview while drawing: `Tool::preview()` returns a temporary `Shape` (or null); the canvas draws it
with the same visitor in a highlight style. It is never inserted into the Document.

## Key types (all in namespace `minicad`)
| Type | Header | Responsibility |
|---|---|---|
| `Vec2`, `BoundingBox` | `core/Vec2.h`, `core/BoundingBox.h` | value types, world space, `double` |
| `Shape` (abstract) | `core/Shape.h` | `id`, `clone`, `boundingBox`, `hitTest`, `translate`, `type`, `accept` |
| `ShapeVisitor` | `core/ShapeVisitor.h` | `visit(const Line&)`, `visit(const Circle&)`, `visit(const Rect&)`, `visit(const Polyline&)` |
| `Document` | `core/Document.h` | owns `unique_ptr<Shape>`, assigns ids, z-order = vector order, single selection |
| `Command` | `core/Command.h` | `execute(Document&)`, `undo(Document&)`, `name()` |
| `CommandStack` | `core/CommandStack.h` | undo/redo stacks; push executes and clears redo |
| `Viewport` | `core/Viewport.h` | scale + offset; `worldToScreen`, `screenToWorld`, `zoomAt`, `panBy`, `fitTo` |
| `Tool` (abstract) | `core/tools/Tool.h` | input state machine; talks to `ToolContext` |
| `DocumentIO` | `core/io/DocumentIO.h` | JSON <-> Document |
| `DxfReader` | `core/io/DxfReader.h` | DXF text -> shapes + warnings |

## Target interfaces (implement exactly; signatures are the contract between tasks)
```cpp
using ShapeId = std::uint64_t;                          // 0 = invalid / unassigned

class Shape {
 public:
  virtual ~Shape() = default;
  ShapeId id() const; void setId(ShapeId);
  virtual std::unique_ptr<Shape> clone() const = 0;     // copies id too
  virtual BoundingBox boundingBox() const = 0;
  virtual bool hitTest(const Vec2& p, double tolerance) const = 0;  // tolerance in WORLD units
  virtual void translate(const Vec2& delta) = 0;
  virtual const char* type() const = 0;                 // "line" "circle" "rect" "polyline"
  virtual void accept(ShapeVisitor&) const = 0;
};

class Document {
 public:
  ShapeId add(std::unique_ptr<Shape>);                  // assigns next id, appends (top of z-order)
  void insertAt(std::size_t index, std::unique_ptr<Shape>);  // keeps the shape's existing id
  std::unique_ptr<Shape> remove(ShapeId);               // returns ownership, nullptr if unknown
  Shape* find(ShapeId); const Shape* find(ShapeId) const;
  std::size_t indexOf(ShapeId) const;                   // npos-like: shapes().size() if absent
  const std::vector<std::unique_ptr<Shape>>& shapes() const;
  Shape* hitTest(const Vec2& p, double tol);            // topmost = last in vector
  BoundingBox extents() const;
  void clear();
  std::optional<ShapeId> selection() const; void select(std::optional<ShapeId>);
  bool dirty() const; void setDirty(bool);
};

struct ToolContext { Document& doc; CommandStack& stack; double hitTolerance; };  // world units
enum class MouseButton { Left, Middle, Right };
enum class Key { Escape, Enter, Delete };
class Tool {
 public:
  virtual ~Tool() = default;
  virtual void mousePress(ToolContext&, const Vec2& world, MouseButton) = 0;
  virtual void mouseMove(ToolContext&, const Vec2& world) = 0;
  virtual void mouseRelease(ToolContext&, const Vec2& world, MouseButton) = 0;
  virtual void key(ToolContext&, Key) = 0;
  virtual void cancel() = 0;
  virtual std::unique_ptr<Shape> preview() const = 0;   // rubber band, or nullptr
};
```

## Invariants (tests should protect these)
1. Shape ids are unique within a Document and never reused after removal in the same session.
2. `undo` after `execute` restores the Document to an observably identical state (ids, order, geometry).
3. `redo` stack is cleared by any new `push`.
4. A drag-move creates exactly ONE `MoveShapeCommand` (on mouse release).
5. Hit-test tolerance is constant in SCREEN pixels: UI passes `5 px / viewport.scale()` as world units.
6. Loading a file never leaves a half-filled Document: build into a temporary, then swap on success.

## Why this shape suits AI-assisted development
- Small files with one job: an AI can hold the whole relevant context in one read.
- Everything important is testable headlessly (`core` only), so `check.sh` gives a trustworthy verdict.
- Explicit interfaces above remove guesswork between tasks.
- Mechanical rule enforcement (`arch_check.sh`) replaces human review for the most common drift.

---

# Part 4: Decisions



| ID | Decision | Reason |
|----|----------|--------|
| D1 | JSON via `nlohmann/json` (FetchContent, pinned v3.11.3), not `QJsonDocument` | keeps `core` Qt-free and unit-testable |
| D2 | Tools are Qt-free state machines in `core/tools/` | testable without a display; UI only translates events |
| D3 | `Viewport` lives in `core/` | pure math; zoom/pan bugs are caught by unit tests |
| D4 | `file(GLOB_RECURSE ... CONFIGURE_DEPENDS)` in CMake | adding files needs no CMake edits, fewer AI mistakes |
| D5 | Single selection (`optional<ShapeId>`) stored in `Document` | simplest thing that meets the MVP |
| D6 | Rendering through `ShapeVisitor` | keeps drawing code out of `core` without `dynamic_cast` chains |
| D7 | `double` world units, Y up; Y flip only in `Viewport` | one place for coordinate bugs |
| D8 | Catch2 v3 for tests | single dependency, readable test names, `[tags]` filtering |
| D9 | Includes rooted at `src/` (`#include "core/Vec2.h"`) | unambiguous paths, no `../` |
| D10 | Warnings-as-errors in `check.sh` only (`MINICAD_WERROR=ON`) | strict for AI loop, friendly for first-time builders |

---

# Part 5: Task queue

## T01: Shape base, ShapeVisitor, Line
**Goal:** the abstract `Shape` and the first concrete shape.
**Depends on:** T00.
**Files:** create `core/Shape.h`, `core/ShapeVisitor.h`, `core/Line.h`, `core/Line.cpp`, `tests/test_line.cpp`.
**Contract:** exactly the `Shape` interface in `docs/ARCHITECTURE.md`. `ShapeVisitor` forward-declares all four shape classes and has pure virtual `visit(const X&)` for each (Circle/Rect/Polyline visits exist now; their classes arrive in T02, so forward declarations are enough).
`Line`: public `Vec2 a, b` plus constructor `Line(Vec2 a, Vec2 b)`. `type()` returns `"line"`. Copy constructor protected in `Shape`; `clone()` copies the id.
**Tests first** (`[shapes][line]`): boundingBox covers both endpoints regardless of order; hitTest true within tolerance, false outside, true near endpoints; hitTest on a degenerate line (a==b); translate moves both points; clone is independent (mutating the clone does not change the original) and keeps the id; `accept` calls `visit(const Line&)` on a test visitor.
**Done when:** `check.sh` passes; tests above exist and pass.
**Out of scope:** other shapes, Document, rendering.

## T02: Circle, Rect, Polyline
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

## T03: Document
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

## T04: Command, Commands, CommandStack
**Goal:** undo/redo machinery.
**Depends on:** T03.
**Files:** create `core/Command.h`, `core/Commands.h/.cpp`, `core/CommandStack.h/.cpp`, `tests/test_commands.cpp`.
**Contract:**
- `Command`: `execute(Document&)`, `undo(Document&)`, `name()`.
- `AddShapeCommand(unique_ptr<Shape>)`: execute adds and remembers the id; undo removes by id and keeps ownership of the shape so a later redo re-adds the SAME object with the SAME id (use `insertAt` at the original index).
- `DeleteShapeCommand(ShapeId)`: execute removes, remembers index and ownership; undo `insertAt` original index.
- `MoveShapeCommand(ShapeId, Vec2 delta)`: execute `translate(delta)`, undo `translate(-delta)`.
- `CommandStack`: `push(unique_ptr<Command>, Document&)` executes then stores and clears redo; `undo`, `redo`, `canUndo`, `canRedo`, `clear`, and `undoName()/redoName()` for menu text. Undo/redo on an empty stack are safe no-ops. Set `doc.setDirty(true)` after every execute/undo/redo.
**Tests first** (`[commands]`): add->undo->redo preserves id and geometry; delete->undo restores index in a 3-shape doc; move->undo returns exact original geometry; new push clears redo; undo/redo on empty stack do nothing; multiple undos in LIFO order; names exposed.
**Done when:** `check.sh` passes; invariant 2 in `ARCHITECTURE.md` is covered by tests.
**Out of scope:** command merging, macro commands.

## T05: JSON save/load
**Goal:** persist a Document.
**Depends on:** T03.
**Files:** modify `src/core/CMakeLists.txt` (add nlohmann_json via FetchContent, pinned `v3.11.3`, link PRIVATE to `minicad_core` so the JSON library never leaks into public headers); create `core/io/DocumentIO.h/.cpp`, `tests/test_io.cpp`.
**Contract:** format in `docs/SPEC.md`.
```cpp
struct IoResult { bool ok{false}; std::string error; std::vector<std::string> warnings; };
IoResult saveDocument(const Document&, const std::filesystem::path&);   // temp file + rename
IoResult loadDocument(Document&, const std::filesystem::path&);         // builds temp doc; swaps only on success
std::string toJson(const Document&); IoResult fromJson(Document&, const std::string&);  // string versions, used by tests
```
Unknown shape type -> warning, skipped. Missing/newer `version` -> `ok=false` with clear message. Invalid JSON -> `ok=false`. Loaded document has `dirty=false`, ids reassigned from 1.
**Tests first** (`[io]`): round-trip of one of each shape equals original geometry; bad version rejected and target Document untouched; unknown type skipped with warning; malformed JSON rejected; save to a temp path then load; missing file gives `ok=false`.
**Done when:** `check.sh` passes; `samples/sample.json` exists and loads in a test.
**Out of scope:** DXF, UI.

## T06: DXF reader
**Goal:** import LINE and CIRCLE from ASCII DXF.
**Depends on:** T02.
**Files:** create `core/io/DxfReader.h/.cpp`, `tests/test_dxf.cpp`, `samples/sample.dxf`.
**Contract:** rules in `docs/SPEC.md`.
```cpp
struct DxfResult { std::vector<std::unique_ptr<Shape>> shapes; std::vector<std::string> warnings; };
DxfResult readDxf(std::istream&);
DxfResult readDxfString(const std::string&);
```
Parse (code, value) line pairs; trim spaces and `\r`; only look inside `SECTION ENTITIES ... ENDSEC`; flush the current entity when the next `0` code arrives. Unknown entities are ignored silently (not warnings). Odd trailing line, bad numbers -> warning, skip that entity. Never throw on bad input.
**Tests first** (`[dxf]`): one LINE; one CIRCLE; mixed with an ARC (ignored); CRLF input; LF input; non-numeric value gives warning and skips; empty input; entities outside ENTITIES section ignored; missing radius gives warning.
**Done when:** `check.sh` passes.
**Out of scope:** binary DXF, LWPOLYLINE, layers, export.

## T07: Platform layer
**Goal:** isolate OS specifics behind one header.
**Depends on:** T00.
**Files:** create `src/platform/CMakeLists.txt`, `Platform.h`, `Platform_linux.cpp`, `Platform_win.cpp`, `tests/test_platform.cpp`.
**Contract:**
```cpp
namespace minicad::platform {
std::filesystem::path configDir();   // Linux: $XDG_CONFIG_HOME/minicad or ~/.config/minicad; Windows: %APPDATA%\minicad
std::string osName();                // "Linux" | "Windows"
std::filesystem::path normalizePath(const std::string& utf8);  // converts backslashes on non-Windows, uses std::filesystem
}
```
CMake: library `minicad_platform`; `if(WIN32)` use `Platform_win.cpp` else `Platform_linux.cpp`. `Platform_win.cpp` may use Win32 APIs but is never built on Linux. `tests/CMakeLists.txt`: link `minicad_platform` (if the target exists).
**Tests first** (`[platform]`): osName non-empty and matches build OS; configDir ends with `minicad`; normalizePath("a\\b\\c.txt") yields components a, b, c.txt on Linux.
**Done when:** `check.sh` passes. R1 note: OS headers are allowed here, NOT in core.
**Out of scope:** using it from the UI (T12 may).

## T08: Viewport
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

## T09: Qt shell
**Goal:** a window that renders a Document with zoom/pan and cursor coordinates.
**Depends on:** T03, T08. Requires Qt6 (`sudo apt install qt6-base-dev`).
**Files:** create `src/ui/CMakeLists.txt` (target `minicad`, `AUTOMOC ON`, link `Qt6::Widgets minicad_core`), `ui/main.cpp`, `ui/MainWindow.h/.cpp`, `ui/CanvasWidget.h/.cpp`, `ui/PainterVisitor.h/.cpp`, `tests/ui_smoke.cmake` or a small ctest that runs the app with `--smoke`.
**Contract:**
- `MainWindow` owns `Document`, `CommandStack`; central widget `CanvasWidget`; status bar label shows `X: 12.34  Y: 56.78`.
- `CanvasWidget`: owns `Viewport`; `paintEvent` fills background, draws every shape through `PainterVisitor` (antialiasing, cosmetic pen width 1, selected shape width 3 and highlight color); wheel = `zoomAt(cursor, 1.15 or 1/1.15)`; middle-drag = `panBy`; `resizeEvent` updates view size; emits `cursorMoved(Vec2 world)`.
- `main.cpp` accepts `--smoke`: construct window, add 3 sample shapes, render once offscreen (`QWidget::grab`), exit 0.
- Hard-code a few demo shapes at startup for now (removed in T12).
**Tests first:** the `--smoke` run registered with `add_test` using `QT_QPA_PLATFORM=offscreen`.
**Done when:** `check.sh` passes (smoke included); `./scripts/run.sh` shows shapes, wheel zoom centers on cursor, middle-drag pans.
**Out of scope:** tools, menus, file dialogs.

## T10: Drawing tools
**Goal:** Line, Circle, Rect, Polyline tools as Qt-free state machines, wired into the canvas.
**Depends on:** T04, T09.
**Files:** create `core/tools/Tool.h` (also defines `ToolContext`, `MouseButton`, `Key`), `core/tools/LineTool.*`, `CircleTool.*`, `RectTool.*`, `PolylineTool.*`, `tests/test_tools_draw.cpp`; modify `ui/CanvasWidget.*`, `ui/MainWindow.*` (toolbar with checkable actions).
**Contract:** interface in `docs/ARCHITECTURE.md`; behaviors in `docs/SPEC.md` (Tool behavior). Completing a shape pushes `AddShapeCommand`. Degenerate results (zero length, zero radius, zero-size rect, <2 polyline points) are discarded without a command. `preview()` returns the in-progress shape or nullptr. `cancel()` and `Key::Escape` reset the tool. Canvas forwards mouse events (converted via `Viewport`) to the active tool and draws `preview()` in a highlight style; middle button never reaches the tool (it pans).
**Tests first** (`[tools]`): for each tool, simulate events on a real `Document`+`CommandStack` and assert: shape created with expected geometry; one undo step per shape; preview present mid-gesture and null after; Esc cancels with no command; degenerate input creates nothing; polyline finishes on Enter and on right-click, needs >= 2 points.
**Done when:** `check.sh` passes; shapes can be drawn by hand in the GUI.
**Out of scope:** selection, snapping.

## T11: SelectTool: select, move, delete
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

## T12: Wire menus, undo/redo, open/save, DXF import
**Goal:** complete the user-facing MVP.
**Depends on:** T05, T06, T11.
**Files:** modify `ui/MainWindow.*`; remove demo shapes; optionally use `platform::configDir()` for last-used directory.
**Contract:**
- File: New (ctrl+N), Open (ctrl+O), Save (ctrl+S), Save As, Import DXF, Quit. Edit: Undo (ctrl+Z), Redo (ctrl+Y / ctrl+shift+Z), Delete. Undo/Redo actions enable/disable via `canUndo/canRedo` and show `undoName()`.
- Use `saveDocument/loadDocument/readDxf`; show `IoResult.error` or warnings in a `QMessageBox`; never crash on bad files.
- Unsaved-changes prompt on New/Open/Quit when `doc.dirty()`. Window title shows file name and `*` when dirty.
- After Open or Import call `viewport.fitTo(doc.extents())`.
**Tests first:** core logic is already tested; add a `--smoke` extension that loads `samples/sample.json` and `samples/sample.dxf` and renders. Manual checklist in `STATUS.md`.
**Done when:** `check.sh` passes; manual run: draw -> save -> new -> open restores the drawing; undo/redo works from menu and keys.
**Out of scope:** recent files, preferences.

## T13: CI
**Goal:** GitHub Actions builds and tests on every push.
**Files:** `.github/workflows/ci.yml` (already stubbed; verify it works), add a README badge.
**Contract:** ubuntu-latest; install `build-essential cmake ninja-build qt6-base-dev libgl1-mesa-dev`; run `./scripts/check.sh`.
**Done when:** workflow file is valid YAML and `check.sh` is the only build step.

## T14: Porting notes + legacy demo
**Goal:** the part that speaks directly to the job description.
**Files:** `legacy/legacy_win.cpp` (Windows-only style code, NOT built), `legacy/legacy_portable.cpp` (same behavior, portable, built as a tiny test target `legacy_demo` and covered by one test), `docs/PORTING_NOTES.md`.
**Contract:** `legacy_win.cpp` must visibly use: `<windows.h>`, `DWORD`/`HANDLE`, `CreateFileA`, `fopen_s`, `strcpy_s`, backslash paths, `_MAX_PATH`, `__declspec(dllexport)`, `wchar_t`, `Sleep`. The portable file replaces each with standard C++17. `PORTING_NOTES.md` has one row per issue: Windows pattern | why it breaks on Linux | portable fix | where in this repo. Cover at minimum: windows.h types, path separators, include-name case sensitivity, `wchar_t` size, `__declspec`, `_MAX_PATH`/`*_s` functions, CRLF vs LF, `.lib/.dll` vs `.a/.so`, `Sleep`, registry vs config dir. Add a short "How I verified" section (CI build on Linux, tolerant DXF parser for CRLF).
**Done when:** `check.sh` passes and the notes read well to a human who has never seen the repo.

## T15: README and final polish
**Files:** `README.md`, `docs/demo.gif` (screen capture of drawing, zoom, undo), badge.
**Contract:** README has: one-paragraph pitch, GIF, features list, build/run commands, architecture tree + the "core vs ui" rationale, testing, porting-notes link, limitations/next steps. English, under ~120 lines.
**Final checks:** fresh clone builds; `check.sh` passes; `git log` readable; `STATUS.md` all DONE; remove stray TODOs.

