# 360str2EMU — Full-System Roadmap

This roadmap distinguishes existing Xenia functionality from work that 360str2 still needs. It is a research plan, not a claim that the listed features already work.

## 1. Preserve and establish the Xenia baseline

**Existing upstream areas identified in this fork:**
- PowerPC CPU translation and execution.
- GPU and graphics command processing.
- Guest memory management.
- XEX loading and kernel emulation.
- Xbox kernel and XAM API shims.
- Audio, input, and content-management components.

**Work:** keep the upstream build reproducible, document local changes, and add 360str2 changes in focused commits.

## 2. Map the retail system boot path

Research and document the boot stages and interfaces required to start a retail Xbox 360 system from user-provided system data. Identify which stages Xenia already models, which are approximated for title launching, and which are absent.

Deliverables:
- Boot-stage architecture notes with source references.
- A clear inventory of required user-provided files and validation rules.
- A testable boot-state model with explicit failure diagnostics.

## 3. Hypervisor and low-level system behavior

Investigate the boundary between Xenia's existing kernel emulation and the lower-level behavior needed for a full system boot. Prioritize documented interfaces, memory translation, exception behavior, privileged operations, and device access.

Do not treat isolated address calculations or reverse-engineering notes as a working hypervisor implementation. Every behavior needs evidence, tests, and a stated confidence level.

## 4. NAND, storage, and devices

Design read-only inspection and safe mounting first. Add emulated device interfaces incrementally, with clear separation between:
- User-supplied system data.
- Virtual storage managed by the emulator.
- Host files and directories.
- Guest-visible Xbox storage devices.

Never require a user's physical console drive to be formatted or repartitioned.

## 5. Xbox 360 Dashboard as guest software

The objective is to boot and run the actual user-supplied Dashboard within the emulated Xbox environment.

Required prerequisites include a sufficiently complete boot path, compatible kernel/XAM behavior, graphics, input, storage/content services, and other Dashboard dependencies. A host-side imitation UI is not a substitute.

Initial milestones:
1. Determine the Dashboard's expected launch path and dependencies.
2. Implement missing system interfaces in Xenia's existing architecture.
3. Add controlled boot tests using legally supplied system files.
4. Validate Dashboard navigation, profiles, settings, and storage features one subsystem at a time.

## 6. 360str2 host interface

Keep host controls separate from the guest Dashboard:
- Boot, pause, stop, and reset.
- Controller mapping and diagnostics.
- User-selected system-data and game paths.
- Virtual storage configuration.
- Logs, compatibility reports, and crash diagnostics.

## 7. Validation and release gates

Do not label a feature working until it has a reproducible test. Track:
- Build and CI status.
- Unit and integration tests.
- Boot-stage reached and failure reason.
- Dashboard launch and navigation status.
- Known regressions against upstream Xenia.

## Scope and safety

Do not commit Microsoft firmware, Dashboard packages, NAND dumps, console keys, or game dumps. Keep test fixtures synthetic or otherwise redistributable. Preserve Xenia's LICENSE and source notices.
