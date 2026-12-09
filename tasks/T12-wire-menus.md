# T12: Wire menus, undo/redo, open/save, DXF import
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
