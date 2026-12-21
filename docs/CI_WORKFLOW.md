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

## 3. Build caches

The Windows workflow uses two separate caches:

- **Git submodules:** restores `third_party` and `.git/modules`, then runs
  `git submodule sync` and `git submodule update --init --recursive` so the
  working trees are checked out at the exact revisions recorded by the commit.
  Checkout credentials are not persisted in this workflow.
- **Build outputs:** restores the `build` directory from the most recent
  compatible branch cache. This can reduce incremental build work, but does not
  eliminate compilation or test execution.

Caches are refreshed after successful runs. A cache hit confirms restoration,
not necessarily a shorter overall workflow; compare step durations to measure
actual savings. Toolchain changes and large source changes can still require a
long build.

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

## Build artifacts

After a successful full Windows build, the workflow uploads the contents of
`build/bin/Windows/Release/` as the `360str2EMU-windows-x64` Actions artifact.
The artifact is retained for 7 days and can be downloaded from that workflow
run's **Artifacts** section. It is a build package for later testing/deployment,
not a ready-to-use cloud VM. It contains no Dashboard, firmware, NAND, keys, or
game files. The Dashboard launch path remains unverified at runtime.
