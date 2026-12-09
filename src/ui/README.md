# src/ui: module contract (created in T09)
Thin Qt shell. Rules:
- No business logic. Translate Qt events -> core calls; draw core shapes with `QPainter`.
- Never mutate `Document` directly; push a `Command` through `CommandStack`.
- Anything that can be decided without Qt belongs in `core/` (and gets a unit test).
- After any change to the document, call `CanvasWidget::update()`.
