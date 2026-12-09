# T04: Command, Commands, CommandStack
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
