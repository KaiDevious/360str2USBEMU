# System Boot Foundation

**Status: lifecycle and device-plan scaffolding only. This is not a working Xbox 360 boot implementation.**

The current foundation is in:

- `src/xenia/emulator.h` — exposes `Emulator::PrepareSystemBoot(path)` and read-only status access, without changing title-launch behavior.
- `src/xenia/kernel/system_boot.h`
- `src/xenia/kernel/system_boot.cc`
- `src/xenia/kernel/testing/system_boot_test.cc`

## Purpose

`SystemBootController` tracks a future system-boot attempt separately from Xenia's existing game/title launch path. It gives later boot-stage work a small, explicit lifecycle instead of mixing console startup into `Emulator::CompleteLaunch`.

`SystemBootDevicePlan` is a separate planning layer for future guest-device mounts. It prevents device-layout decisions from being mixed into the existing title-launch path before the actual system boot stages are understood.

The kernel Premake project uses `recursive_platform_files()`, so the new root-level kernel source/header files are included by the existing source collection rule.

## Current lifecycle

```text
Idle
  |
  v
ValidatingSource -- validation error --> Failed
  |
  v
Ready
  |
  v
Booting
  |
  v
Running
```

- `ValidateSource(path)` accepts only a non-empty path to an existing, regular, non-empty file.
- `BeginBoot()` changes `Ready` to `Booting`.
- `MarkRunning()` changes `Booting` to `Running`.
- Invalid transitions fail closed with `kInvalidTransition`.
- `Reset()` clears the selected path and returns to `Idle`.

These transitions currently update bookkeeping only. In particular, `MarkRunning()` is not connected to an executing guest or firmware stage and must not be interpreted as proof of a successful console boot.

## Device plan

`SystemBootDevicePlan::AddReadOnlyDevice(type, mount_path, backing_path)` currently:

- Accepts only absolute guest paths beginning with a backslash.
- Rejects empty, malformed, dot-segment, and duplicate mount paths (duplicate comparison is case-insensitive).
- Requires an existing directory for `kHostDirectory`.
- Requires an existing, non-empty regular file for `kDiscImage` and `kStfsContainer`.
- Stores every accepted spec as read-only.
- Reports a typed error and does not append a spec when validation fails.
- Supports `Clear()` to discard the planned entries.

**This is a plan, not a mount operation.** It does not instantiate `HostPathDevice`, `DiscImageDevice`, or `StfsContainerDevice`; it does not call `Initialize()`; and it does not register anything with `VirtualFileSystem`. For disc images and STFS containers it checks only the host filesystem object type and non-zero size, not the file format or integrity.

## Xenia VFS integration findings

The inspected Xenia VFS API exposes `Device::Initialize()` separately from `VirtualFileSystem::RegisterDevice()`. Existing launch code initializes each concrete device first and registers it afterward. `RegisterDevice()` itself simply stores the device and does not initialize it.

The existing concrete devices include read-only host-path, disc-image, and STFS implementations. Their existence does not make them suitable for a NAND image or establish the retail boot storage layout. The device plan deliberately does not guess that mapping.

## Validation boundary

Source validation is intentionally format-agnostic. It does not claim that the selected file is a valid NAND image or supported system image. It does not inspect file contents, decrypt or authenticate data, access console keys, execute firmware, or modify the source.

The device plan likewise does not parse or modify its backing paths. It only validates the path shape and broad host filesystem type. All planned entries are read-only.

## Not implemented yet

- NAND or flash parsing.
- Boot ROM, bootloader, or hypervisor execution.
- SMC, EEPROM, or console configuration emulation.
- A verified retail boot-time storage/device layout.
- Actual VFS device initialization and registration for system boot.
- Retail kernel startup or Dashboard loading.
- Emulator UI or command-line wiring.
- Actual boot execution through `Emulator::PrepareSystemBoot` (that method currently validates the source only).
- Unit tests have been added, but have not yet been run in a build environment.

## Next implementation step

Determine the required boot-time device layout from verified Xenia and Xbox 360 boot architecture, then implement a separate initializer that creates the appropriate concrete devices, calls each device's `Initialize()`, and registers them with the system-boot VFS only after successful initialization. Do not connect that initializer to normal title launching or treat NAND as a disc image.
