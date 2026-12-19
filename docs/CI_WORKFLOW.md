# CI workflow

360str2 uses two validation paths so ordinary commits get a quick response without
rebuilding the full emulator every time.

## 1. Fast validation

`.github/workflows/fast-validation.yml` runs on every push and pull request to
`360str2-development`. It performs a whitespace/error check on the changed diff
with `git diff --check`. This is a lightweight repository check, not a C++
compile or runtime test.

## 2. Full Windows build and tests

`.github/workflows/windows-build.yml` performs the full Windows x64 build and
runs the base, PPC, and 360str2 system-boot test suites.

Run the full workflow in either of these ways:

- Add `[full-ci]` to a commit message when pushing a milestone or significant
  code change.
- Open GitHub Actions, select **Windows build and tests**, and choose
  **Run workflow** on `360str2-development`.

Documentation-only pushes are excluded from the full build. Manual runs are
not excluded by path filters. The repository default branch is `master`, so a
scheduled workflow would run against that branch rather than this development
branch; scheduled execution is therefore intentionally not enabled here.

## 3. Build cache

The Windows workflow restores the `build` directory from the most recent
compatible branch cache and saves a new cache for each run. This can reduce
setup and incremental build work, but cache misses, toolchain changes, or
large source changes can still require a long build. The first run after
enabling caching is expected to populate the cache.

## What each result means

- **Fast validation passed:** changed lines have no whitespace errors detected
  by Git. It does not prove the code compiles.
- **Full Windows CI passed:** the configured targets built and the configured
  test suites passed for that commit.
- **Dashboard runtime compatibility:** still requires a separate runtime test
  with a user-supplied Dashboard image; neither workflow claims that it has
  been tested.

The full workflow is intentionally not run for every ordinary push. Use it
before milestones, after significant build-system or C++ changes, and whenever
the fast check or local evidence suggests a deeper validation is needed.
