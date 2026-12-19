# Boot-Path Audit: Xenia Baseline vs. 360str2 Full-System Goal

**Audit scope:** source inspection of the fork at the time of this commit. This document records what the code currently does and what is still missing for the stated goal of booting an Xbox 360 system into its actual Dashboard.

## Executive finding

The current Xenia baseline is primarily a **title-launch emulator**. It initializes host-side emulation subsystems, creates an emulated kernel state, registers high-level Xbox kernel/XAM modules, mounts a game or host directory into a virtual filesystem, loads a user XEX, and starts that module's guest thread.

The inspected path does **not** start from a retail NAND image, execute a console boot ROM/bootloader chain, initialize a retail hypervisor from firmware, or transition through a system-shell boot sequence into the Dashboard. Therefore, the presence of Xbox kernel and XAM implementations is valuable groundwork, but it is not equivalent to full console boot or Dashboard support.

## Observed startup path in this fork

### A. Host process and emulator setup

File: [src/xenia/emulator.cc](../src/xenia/emulator.cc)

Emulator::Setup(...) performs the following sequence:
1. Establishes the guest clock configuration.
2. Creates and initializes the guest memory system.
3. Creates the CPU processor and selects a host execution backend.
4. Creates audio, graphics, and input subsystems through host-provided factories.
5. Creates the virtual filesystem.
6. Constructs KernelState.
7. Sets up graphics and audio against that kernel state.
8. Registers Xenia's HLE implementations of xboxkrnl.exe, xam.xex, and xbdm.xex.
9. Installs host exception handling.

**Interpretation:** this is host-side emulator initialization and HLE kernel setup. It is not a retail console power-on sequence.

### B. Guest content mounting

File: [src/xenia/emulator.cc](../src/xenia/emulator.cc)

The public launch routes are selected by file extension:
- LaunchXexFile mounts the containing host directory using HostPathDevice, then maps it to game:\\ and d:\\.
- LaunchDiscImage mounts a disc image as \\Device\\Cdrom0.
- LaunchStfsContainer mounts an STFS container as \\Device\\Cdrom0.
- FindLaunchModule selects a module, normally default.xex, with a special case for XNA package metadata.

These are content/title launch paths. They do not parse or boot a console NAND image.

### C. HLE kernel and system services

Files:
- [src/xenia/kernel/kernel_state.cc](../src/xenia/kernel/kernel_state.cc)
- [src/xenia/kernel/kernel_state.h](../src/xenia/kernel/kernel_state.h)
- [src/xenia/kernel/xam/xam_module.cc](../src/xenia/kernel/xam/xam_module.cc)
- [src/xenia/kernel/xam/app_manager.cc](../src/xenia/kernel/xam/app_manager.cc)
- [docs/kernel.md](kernel.md)

KernelState is constructed using the emulator's already-created memory, processor, and virtual filesystem. It creates XAM app/content/profile managers and registers XAM app handlers.

The kernel documentation explicitly describes Xenia's kernel APIs as native host functions (HLE shims). The emulator registers its Xbox kernel and XAM module implementations as HLE modules; this is not evidence that retail kernel binaries are being booted.

### D. User module launch

File: [src/xenia/emulator.cc](../src/xenia/emulator.cc)

CompleteLaunch(...):
1. Adds compatibility-oriented null devices for selected raw disk paths.
2. Obtains the XAM module for launch requests.
3. Calls KernelState::LoadUserModule(module_path).
4. Reads title execution metadata and optional XDBF resources.
5. Initializes shader storage.
6. Calls KernelState::LaunchModule(module) and stores the resulting main thread.

This is the current guest execution entry point: load a selected user module and launch it. There is no observed retail bootloader-to-dashboard handoff in this path.

## Gap assessment

| Subsystem | What the inspected baseline provides | What 360str2 still needs |
|---|---|---|
| Host startup | Emulator application and subsystem setup | Keep; add a distinct system-boot mode |
| CPU / guest memory | Xenia processor and memory infrastructure | Verify low-level boot requirements and privileged-state coverage |
| GPU / audio / input | Host-backed guest graphics, audio, and HID systems | Validate initialization and behavior during Dashboard boot |
| Kernel | HLE xboxkrnl.exe implementation | Identify and implement system-boot behavior not covered by title HLE |
| XAM | HLE xam.xex, app manager, content/profile services | Complete Dashboard-specific service coverage |
| Virtual filesystem | Host paths, disc images, STFS containers, device mappings | NAND/flash-backed virtual devices and correct boot-time mount layout |
| Boot chain | No retail boot chain observed in inspected startup path | Research boot ROM/bootloaders, image verification/decryption boundaries, handoffs, and required state |
| Hypervisor | No retail hypervisor startup observed in inspected path | Define supported privileged execution, memory translation, interrupts, and system calls from evidence |
| Dashboard | No Dashboard-specific system boot path observed | Load and run user-supplied Dashboard as guest system software |
| Console configuration | Some emulator and title configuration | Emulated EEPROM/SMC/configuration/device state as required by boot research |

The table is intentionally conservative: absence from the inspected path does not prove that no related helper exists elsewhere in the repository. It does establish that the current top-level startup flow does not invoke a full retail boot sequence.

## Recommended implementation order

### Milestone 1 — Establish a testable boot contract

Before adding a bootloader, specify the inputs and observable states:
- A user-selected system-data source, with a documented supported format.
- A read-only validation/inspection stage.
- Explicit boot states and error codes (missing file, unsupported image, invalid metadata, unsupported boot stage).
- A boot trace that records state transitions without logging secrets or dumping protected data.
- Synthetic fixtures for tests; do not put console dumps, firmware, keys, Dashboard packages, or game images in Git.

### Milestone 2 — Research the actual boot chain

Create a source-backed boot-stage map. For every stage, record what executes, its input and output state, memory and device assumptions, what Xenia already models, what is unknown or unimplemented, and a reproducible test or evidence reference.

Do not assume that a retail boot chain can be replaced by calling LoadUserModule. That method is a title-module loader, not a console power-on mechanism.

### Milestone 3 — Add an explicit system-boot architecture

Keep system boot separate from the current title-launch path until the new path has its own tests. Reuse Xenia's memory, CPU, GPU, kernel, and virtual-device infrastructure where technically appropriate; avoid a parallel emulator implementation.

### Milestone 4 — Dashboard bring-up

Only attempt Dashboard launch after the required boot stages and services have been identified and implemented. Treat the Dashboard as guest software, not a host-rendered imitation. Test each dependency separately and document unsupported services.

## Safety and data handling

- Do not add Microsoft firmware, NAND images, console keys, Dashboard files, or game dumps to this repository.
- Do not ask users to upload secrets or publish keys in issue reports.
- Use user-supplied system data only where the user is legally entitled to use it.
- Prefer read-only inspection and virtual storage. Never require modifying or formatting a physical Xbox drive.
- Keep test fixtures synthetic or redistributable.

## Source files inspected

- src/xenia/emulator.cc — Emulator::Setup, launch routing, CompleteLaunch, and FindLaunchModule.
- src/xenia/kernel/kernel_state.cc and .h — kernel-state construction, module loading, and user-module lifecycle.
- src/xenia/kernel/xam/xam_module.cc — XAM HLE export registration.
- src/xenia/kernel/xam/app_manager.cc — registered XAM app handlers.
- docs/kernel.md — Xenia's documented HLE kernel-shim model.