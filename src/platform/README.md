# src/platform: module contract (created in T07)
All OS-specific code lives here behind `Platform.h`. `Platform_linux.cpp` and `Platform_win.cpp` are
selected by CMake (`if(WIN32)`). Nothing in `core/` may include these files' OS headers.
