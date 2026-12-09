# T06: DXF reader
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
