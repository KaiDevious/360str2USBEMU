# System Boot Foundation

**Status: lifecycle scaffold only. This is not a working Xbox 360 boot implementation.**

The first code foundation for full-system boot is in:

- `src/xenia/emulator.h` — exposes `Emulator::PrepareSystemBoot(path)` and read-only status access, without changing title-launch behavior.

- `src/xenia/kernel/system_boot.h`
- `src/xenia/kernel/system_boot.cc`

## Purpose

`SystemBootController` tracks a future system-boot attempt separately from Xenia's existing game/title launch path. It gives later boot-stage work a small, explicit lifecycle instead of mixing console startup into `Emulator::CompleteLaunch`.

The kernel Premake project uses `recursive_platform_files()`, so the new root-level kernel source/header files are included by the existing source collection rule. No project-file edit was needed.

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

## Validation boundary

Source validation is intentionally format-agnostic. It does not claim that the file is a valid NAND image or supported system image. It does not inspect file contents, decrypt or authenticate data, access console keys, execute firmware, or modify the source.

The error enum distinguishes missing input, missing files, non-regular files, empty files, filesystem errors, and invalid state transitions.

## Not implemented yet

- NAND or flash parsing.
- Boot ROM, bootloader, or hypervisor execution.
- SMC, EEPROM, or console configuration emulation.
- Boot-time storage/device layout.
- Retail kernel startup or Dashboard loading.
- Emulator UI or command-line wiring.
- Actual boot execution through `Emulator::PrepareSystemBoot` (that method currently validates the source only).
- The initial unit tests are present, but have not yet been run in a build environment.

## Next implementation step

Add unit tests for every state transition and source-validation outcome, then wire the controller into a distinct system-boot entry point. Only after that should individual boot stages be introduced behind explicit interfaces.
