# T07: Platform layer
**Goal:** isolate OS specifics behind one header.
**Depends on:** T00.
**Files:** create `src/platform/CMakeLists.txt`, `Platform.h`, `Platform_linux.cpp`, `Platform_win.cpp`, `tests/test_platform.cpp`.
**Contract:**
```cpp
namespace minicad::platform {
std::filesystem::path configDir();   // Linux: $XDG_CONFIG_HOME/minicad or ~/.config/minicad; Windows: %APPDATA%\minicad
std::string osName();                // "Linux" | "Windows"
std::filesystem::path normalizePath(const std::string& utf8);  // converts backslashes on non-Windows, uses std::filesystem
}
```
CMake: library `minicad_platform`; `if(WIN32)` use `Platform_win.cpp` else `Platform_linux.cpp`. `Platform_win.cpp` may use Win32 APIs but is never built on Linux. `tests/CMakeLists.txt`: link `minicad_platform` (if the target exists).
**Tests first** (`[platform]`): osName non-empty and matches build OS; configDir ends with `minicad`; normalizePath("a\\b\\c.txt") yields components a, b, c.txt on Linux.
**Done when:** `check.sh` passes. R1 note: OS headers are allowed here, NOT in core.
**Out of scope:** using it from the UI (T12 may).
