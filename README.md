# 360str2EMU

**An Xbox 360 emulation research project based on [Xenia](https://github.com/xenia-project/xenia).**

360str2EMU uses Xenia as its emulation foundation and aims to extend it toward full Xbox 360 system emulation, including boot flow and the Xbox 360 Dashboard as guest software.

> **Development status:** The repository retains the upstream Xenia foundation. A preliminary system-boot lifecycle scaffold and a dedicated Dashboard XEX launch entry point exist. Windows CI now builds the emulator and test targets and passes the existing base/PPC suites plus the 360str2 system-boot tests. Retail boot-chain execution and verified Dashboard runtime compatibility are not implemented; the Dashboard launcher has not yet been runtime-tested.

## Project direction

The target is one integrated emulator, not a separate dashboard mockup or a second emulation engine.

- **Xenia foundation:** retain and extend its PowerPC CPU translation, graphics, memory, kernel, XEX loading, audio, and input systems.
- **System boot:** research and implement the additional boot-chain, system software, hypervisor, NAND and device behavior needed for full-system startup.
- **Xbox 360 Dashboard:** run a legally obtained Dashboard image as guest system software, rather than drawing a web recreation of the Dashboard.
- **360str2 host interface:** provide emulator configuration, controller mapping, storage/media selection, diagnostics, and boot controls separately from the guest Dashboard.
- **Compatibility:** progressively validate system services, applications, and games.

## Current baseline

The fork retains Xenia's upstream source tree and build system. Existing Xenia components include CPU, GPU, kernel, XAM, audio, input, and content-management code. Their presence is useful groundwork, but does **not** establish that retail NAND boot, the hypervisor boot chain, or the Dashboard is supported.

The new `SystemBootController` tracks a separate lifecycle and performs basic, format-agnostic file checks. A Dashboard-specific file picker routes user-supplied `dash.xex` / `$flash_dash.xex` files through Xenia's existing read-only XEX launch path. This is not retail boot and does not guarantee Dashboard compatibility. The system-boot validation tests are now built and run by Windows CI.

- [Dashboard XEX launch](docs/DASHBOARD_LAUNCH.md) — how the dedicated Dashboard launch path works and its current limitations.
- [Dashboard compatibility matrix](docs/DASHBOARD_COMPATIBILITY.md) — test targets and a repeatable record format; Dashboard versions remain untested in this fork.
- [Dashboard XAM test plan](docs/DASHBOARD_XAM_TEST_PLAN.md) — use XAM call logs and repeatable actions to identify runtime compatibility gaps.
- [Remote VM with noVNC](docs/REMOTE_VM_NOVNC.md) — architecture, host requirements, security boundaries, and delivery stages for browser-based access from Xbox Edge.
- [CI workflow](docs/CI_WORKFLOW.md) — fast checks on every change and cached full Windows builds for milestones.
- [System boot foundation](docs/SYSTEM_BOOT_FOUNDATION.md) — lifecycle states, validation boundary, and next steps.
- [Boot-path audit](docs/BOOT_PATH_AUDIT.md) — source-based examination of the current startup path and missing full-system pieces.
- [Full-system roadmap](docs/360str2-system-roadmap.md) — staged development plan.

## Legal and system-file policy

- Xenia's original license and attribution notices are retained. See [LICENSE](LICENSE).
- Keep Microsoft firmware, Dashboard packages, NAND images, console keys, and game files out of this repository.
- The emulator should use files supplied by the user from sources they are legally entitled to use.
- Do not use this project to bypass access controls or enable unauthorized access to services.

## Upstream

This project is based on [xenia-project/xenia](https://github.com/xenia-project/xenia). Preserve upstream copyright notices and applicable license terms when modifying or redistributing code.

## Building

Start with the upstream [Xenia build documentation](docs/building.md). Build instructions and supported platforms may change as 360str2-specific work is added.
