/**
 ******************************************************************************
 * 360str2EMU System Boot Foundation                                         *
 * Copyright (c) 2026 360str2EMU contributors.                               *
 *                                                                            *
 * This file is part of a project based on Xenia. See the root LICENSE for    *
 * Xenia's original license and attribution terms.                            *
 ******************************************************************************
 */

#ifndef XENIA_KERNEL_SYSTEM_BOOT_H_
#define XENIA_KERNEL_SYSTEM_BOOT_H_

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace xe {
namespace kernel {

// High-level lifecycle only. These states do not claim that any retail boot
// stage, firmware image, or Dashboard execution is implemented.
enum class SystemBootState : uint8_t {
  kIdle,
  kValidatingSource,
  kReady,
  kBooting,
  kRunning,
  kFailed,
};

enum class SystemBootError : uint8_t {
  kNone,
  kMissingSource,
  kSourceNotFound,
  kSourceNotRegularFile,
  kSourceEmpty,
  kSourceIoError,
  kInvalidTransition,
};

struct SystemBootStatus {
  SystemBootState state = SystemBootState::kIdle;
  SystemBootError error = SystemBootError::kNone;
};

// Describes a future read-only guest device mount. Adding a spec validates
// the host path and mount name only; it does not create or register a VFS
// Device and does not imply that the backing format is supported.
enum class SystemBootDeviceType : uint8_t {
  kHostDirectory,
  kDiscImage,
  kStfsContainer,
};

enum class SystemBootDeviceError : uint8_t {
  kNone,
  kMissingMountPath,
  kInvalidMountPath,
  kMissingBackingPath,
  kBackingPathNotFound,
  kBackingPathIoError,
  kBackingPathWrongType,
  kDuplicateMountPath,
};

struct SystemBootDeviceSpec {
  SystemBootDeviceType type;
  std::string mount_path;
  std::filesystem::path backing_path;
  bool read_only = true;
};

class SystemBootDevicePlan {
 public:
  // Accepts only absolute guest device paths and existing backing paths of
  // the expected broad filesystem type. File contents are not inspected.
  bool AddReadOnlyDevice(SystemBootDeviceType type,
                         const std::string& mount_path,
                         const std::filesystem::path& backing_path);

  void Clear();
  const std::vector<SystemBootDeviceSpec>& devices() const { return devices_; }
  SystemBootDeviceError last_error() const { return last_error_; }

 private:
  std::vector<SystemBootDeviceSpec> devices_;
  SystemBootDeviceError last_error_ = SystemBootDeviceError::kNone;
};

// Tracks a future full-system boot independently of Xenia's existing
// title-launch path. Source validation is deliberately format-agnostic: it
// checks only that a user-selected file exists, is regular, and is non-empty.
// It does NOT parse, decrypt, authenticate, or execute console system data.
class SystemBootController {
 public:
  SystemBootController() = default;

  // Starts validation and records the selected source path. A failed
  // validation leaves the controller in kFailed until Reset() is called.
  bool ValidateSource(const std::filesystem::path& source_path);

  // These transitions are placeholders for later, separately implemented
  // boot stages. They currently update lifecycle state only.
  bool BeginBoot();
  bool MarkRunning();

  // Records a fatal error for the current boot attempt.
  void Fail(SystemBootError error);

  // Returns the controller to kIdle and clears the selected source.
  void Reset();

  const SystemBootStatus& status() const { return status_; }
  const std::filesystem::path& source_path() const { return source_path_; }

 private:
  bool RejectInvalidTransition();

  SystemBootStatus status_;
  std::filesystem::path source_path_;
};

}  // namespace kernel
}  // namespace xe

#endif  // XENIA_KERNEL_SYSTEM_BOOT_H_
