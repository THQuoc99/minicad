# T13: CI
**Goal:** GitHub Actions builds and tests on every push.
**Files:** `.github/workflows/ci.yml` (already stubbed; verify it works), add a README badge.
**Contract:** ubuntu-latest; install `build-essential cmake ninja-build qt6-base-dev libgl1-mesa-dev`; run `./scripts/check.sh`.
**Done when:** workflow file is valid YAML and `check.sh` is the only build step.
