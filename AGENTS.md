# MiniCAD: AI Working Contract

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
