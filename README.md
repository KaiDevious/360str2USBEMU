# 360str2EMU

**An Xbox 360 emulation research project based on [Xenia](https://github.com/xenia-project/xenia).**

360str2EMU uses Xenia as its emulation foundation and aims to extend it toward full Xbox 360 system emulation, including boot flow and the Xbox 360 Dashboard as guest software.

> **Development status:** This repository currently contains the upstream Xenia codebase. The 360str2 full-system boot path and Dashboard integration are not implemented yet. A successful fork does not mean the Dashboard can boot today.

## Project direction

The target is one integrated emulator, not a separate dashboard mockup or a second emulation engine.

- **Xenia foundation:** retain and extend its PowerPC CPU translation, graphics, memory, kernel, XEX loading, audio, and input systems.
- **System boot:** research and implement the additional boot-chain, system software, hypervisor, NAND and device behavior needed for full-system startup.
- **Xbox 360 Dashboard:** run a legally obtained Dashboard image as guest system software, rather than drawing a web recreation of the Dashboard.
- **360str2 host interface:** provide emulator configuration, controller mapping, storage/media selection, diagnostics, and boot controls separately from the guest Dashboard.
- **Compatibility:** progressively validate system services, applications, and games.

## Current baseline

The fork retains Xenia's upstream source tree and build system. Existing Xenia components include CPU, GPU, kernel, XAM, audio, input, and content-management code. Their presence is useful groundwork, but does **not** establish that retail NAND boot, the hypervisor boot chain, or the Dashboard is supported.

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
