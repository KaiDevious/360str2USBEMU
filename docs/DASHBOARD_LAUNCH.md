# Dashboard XEX Launch

**Status: a dedicated launch entry point is implemented; Dashboard compatibility is not yet verified in this fork.**

360str2EMU now exposes a Dashboard-specific launch path that reuses Xenia's existing XEX loader. This is intentionally separate from retail console startup.

## How to launch

1. Prepare an extracted Xbox 360 Dashboard directory using files you are legally entitled to use.
2. Keep the Dashboard executable and its supporting files in their extracted directory.
3. In 360str2EMU, choose **File → Open Dashboard…**.
4. Select either `dash.xex` or `$flash_dash.xex`.

The selected file's parent directory is mounted read-only using the same host-directory VFS device and `game:\` / `d:\` aliases used by Xenia's existing naked-XEX launch path. The selected executable is then passed to the existing `CompleteLaunch` / `KernelState::LoadUserModule` pipeline.

## What this does and does not do

- Adds an explicit Dashboard launch command and file picker.
- Accepts only `dash.xex` and `$flash_dash.xex` (case-insensitive filename and extension checks).
- Requires the selected path to be a regular file.
- Leaves normal `LaunchPath`, game XEX, ISO, and STFS launch behavior unchanged.
- Does **not** bundle Dashboard files, firmware, NAND images, keys, or system updates.
- Does **not** implement retail boot ROM, bootloader, hypervisor, SMC, or NAND startup.
- Does **not** guarantee that any particular Dashboard version will boot or work correctly.
- Does **not** implement launching games from inside the Dashboard.

## Compatibility work still needed

Dashboard execution depends on Xenia's existing HLE kernel/XAM implementation and the behavior of the specific Dashboard build. Expect incomplete shell functions, broken URI handlers, missing services, rendering/font issues, or crashes until those gaps are researched and implemented. Validate each Dashboard version independently and record the exact Xenia commit, Dashboard version, settings, and observed behavior.\n\nThe [Xenia Canary Dashboard guide](https://github.com/xenia-canary/xenia-canary/wiki/Dashboard) describes launching an extracted 1888 Dashboard with `dash.xex`, then launching later extracted updates with `$flash_dash.xex`. That older guide warns that versions newer than approximately 13604 may not work. More recent community demonstrations have shown later Metro builds running in particular Canary revisions, so the old version cutoff should not be treated as a universal limit. Compatibility is build-specific. Some demonstrations also use `protect_zero = false`; this is a workaround to test when a build crashes, not a setting that 360str2EMU forces globally.

The launch path itself has not yet been compiled or runtime-tested in this development environment. A successful file selection is not proof that the Dashboard executed. The picker also reports path-resolution and launch failures rather than silently accepting an invalid selection.

## Implementation

- `Emulator::LaunchDashboardXexFile` validates the selected executable and delegates to `LaunchXexFile`.
- **File → Open Dashboard…** provides a dedicated picker.
- The existing `LaunchXexFile` implementation initializes a read-only `HostPathDevice`, registers it, and maps the containing directory to the guest aliases before calling `CompleteLaunch`.

This is Dashboard-as-guest-software support through Xenia's XEX pipeline, not full Xbox 360 system boot.
