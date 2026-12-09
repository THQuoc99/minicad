# Decisions (append-only; add an entry BEFORE changing any of these)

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
