# T09: Qt shell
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
