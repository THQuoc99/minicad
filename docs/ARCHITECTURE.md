# Architecture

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
