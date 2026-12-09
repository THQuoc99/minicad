# src/core: module contract

**Purpose:** all application logic that does not depend on a GUI or an OS.

**Allowed includes:** C++17 standard library, other `core/` headers, (from T05) `nlohmann/json`.
**Forbidden:** any `Q*` header, `<windows.h>`, `<unistd.h>`, `<sys/*>`. `arch_check.sh` fails the build if found.

## Layout
| Path | Role | Task |
|---|---|---|
| `Vec2.h`, `BoundingBox.h`, `Geometry.*` | math primitives | T00 (done) |
| `Shape.h`, `ShapeVisitor.h`, `Line/Circle/Rect/Polyline.*` | shape hierarchy | T01-T02 |
| `Document.*` | owns shapes, ids, z-order, selection | T03 |
| `Command.h`, `Commands.*`, `CommandStack.*` | undo/redo | T04 |
| `io/DocumentIO.*` | JSON save/load | T05 |
| `io/DxfReader.*` | DXF import | T06 |
| `Viewport.*` | world <-> screen math | T08 |
| `tools/*` | input state machines | T10-T11 |

## Invariants
- World space, `double`, Y up.
- `Document` is the only owner of shapes. Everyone else holds `ShapeId` or a non-owning pointer.
- Mutating the document goes through a `Command` (except inside commands and file loading).
- Public API additions need a test.
