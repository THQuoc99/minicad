# MiniCAD

A small 2D CAD editor in C++17 and Qt 6, built Linux-first with a clean split between portable core logic and the GUI.
(Full README is written in task T15.)

## Build
```bash
sudo apt install build-essential cmake ninja-build qt6-base-dev libgl1-mesa-dev
./scripts/check.sh      # architecture rules + build + tests
./scripts/run.sh        # launch (after T09)
```

## Working with an AI assistant
Start every session with `prompts/kickoff.md`. The AI reads `CLAUDE.md`, picks the next task from `STATUS.md`,
works test-first, and must pass `./scripts/check.sh` before committing.
