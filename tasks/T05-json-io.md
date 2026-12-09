# T05: JSON save/load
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
