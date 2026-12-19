/**
 ******************************************************************************
 * 360str2EMU System Boot Foundation                                         *
 * Copyright (c) 2026 360str2EMU contributors.                               *
 *                                                                            *
 * This file is part of a project based on Xenia. See the root LICENSE for    *
 * Xenia's original license and attribution terms.                            *
 ******************************************************************************
 */

#include "xenia/kernel/system_boot.h"

#include <algorithm>
#include <cctype>
#include <string_view>
#include <system_error>

namespace xe {
namespace kernel {

namespace {

std::string FoldMountPath(const std::string& path) {
  std::string folded = path;
  std::transform(folded.begin(), folded.end(), folded.begin(),
                 [](unsigned char value) {
                   return static_cast<char>(std::tolower(value));
                 });
  return folded;
}

bool IsValidGuestDevicePath(const std::string& path) {
  if (path.size() < 2 || path.front() != '\\' ||
      path.back() == '\\' || path.find('/') != std::string::npos) {
    return false;
  }

  size_t component_start = 1;
  while (component_start <= path.size()) {
    const size_t separator = path.find('\\', component_start);
    const size_t component_end =
        separator == std::string::npos ? path.size() : separator;
    const std::string_view component(path.data() + component_start,
                                     component_end - component_start);
    if (component.empty() || component == "." || component == "..") {
      return false;
    }
    if (separator == std::string::npos) {
      break;
    }
    component_start = separator + 1;
  }
  return true;
}

}  // namespace

bool SystemBootDevicePlan::AddReadOnlyDevice(
    SystemBootDeviceType type, const std::string& mount_path,
    const std::filesystem::path& backing_path) {
  last_error_ = SystemBootDeviceError::kNone;

  if (mount_path.empty()) {
    last_error_ = SystemBootDeviceError::kMissingMountPath;
    return false;
  }
  if (!IsValidGuestDevicePath(mount_path)) {
    last_error_ = SystemBootDeviceError::kInvalidMountPath;
    return false;
  }
  if (backing_path.empty()) {
    last_error_ = SystemBootDeviceError::kMissingBackingPath;
    return false;
  }

  const std::string folded_mount_path = FoldMountPath(mount_path);
  const auto duplicate = std::find_if(
      devices_.begin(), devices_.end(), [&](const SystemBootDeviceSpec& spec) {
        return FoldMountPath(spec.mount_path) == folded_mount_path;
      });
  if (duplicate != devices_.end()) {
    last_error_ = SystemBootDeviceError::kDuplicateMountPath;
    return false;
  }

  std::error_code error;
  const auto status = std::filesystem::status(backing_path, error);
  if (error == std::errc::no_such_file_or_directory ||
      (!error && !std::filesystem::exists(status))) {
    last_error_ = SystemBootDeviceError::kBackingPathNotFound;
    return false;
  }
  if (error) {
    last_error_ = SystemBootDeviceError::kBackingPathIoError;
    return false;
  }

  bool expects_directory = false;
  switch (type) {
    case SystemBootDeviceType::kHostDirectory:
      expects_directory = true;
      break;
    case SystemBootDeviceType::kDiscImage:
    case SystemBootDeviceType::kStfsContainer:
      break;
    default:
      last_error_ = SystemBootDeviceError::kBackingPathWrongType;
      return false;
  }

  if (expects_directory != std::filesystem::is_directory(status) ||
      (!expects_directory && !std::filesystem::is_regular_file(status))) {
    last_error_ = SystemBootDeviceError::kBackingPathWrongType;
    return false;
  }

  if (!expects_directory) {
    const auto size = std::filesystem::file_size(backing_path, error);
    if (error) {
      last_error_ = SystemBootDeviceError::kBackingPathIoError;
      return false;
    }
    if (size == 0) {
      last_error_ = SystemBootDeviceError::kBackingPathWrongType;
      return false;
    }
  }

  devices_.push_back({type, mount_path, backing_path, true});
  return true;
}

void SystemBootDevicePlan::Clear() {
  devices_.clear();
  last_error_ = SystemBootDeviceError::kNone;
}

bool SystemBootController::ValidateSource(
    const std::filesystem::path& source_path) {
  if (status_.state != SystemBootState::kIdle) {
    return RejectInvalidTransition();
  }

  status_.state = SystemBootState::kValidatingSource;
  status_.error = SystemBootError::kNone;
  source_path_ = source_path;

  if (source_path_.empty()) {
    Fail(SystemBootError::kMissingSource);
    return false;
  }

  std::error_code error;
  const bool exists = std::filesystem::exists(source_path_, error);
  if (error) {
    Fail(SystemBootError::kSourceIoError);
    return false;
  }
  if (!exists) {
    Fail(SystemBootError::kSourceNotFound);
    return false;
  }

  const bool is_regular_file =
      std::filesystem::is_regular_file(source_path_, error);
  if (error) {
    Fail(SystemBootError::kSourceIoError);
    return false;
  }
  if (!is_regular_file) {
    Fail(SystemBootError::kSourceNotRegularFile);
    return false;
  }

  const std::uintmax_t source_size =
      std::filesystem::file_size(source_path_, error);
  if (error) {
    Fail(SystemBootError::kSourceIoError);
    return false;
  }
  if (source_size == 0) {
    Fail(SystemBootError::kSourceEmpty);
    return false;
  }

  status_.state = SystemBootState::kReady;
  return true;
}

bool SystemBootController::BeginBoot() {
  if (status_.state != SystemBootState::kReady) {
    return RejectInvalidTransition();
  }
  status_.state = SystemBootState::kBooting;
  return true;
}

bool SystemBootController::MarkRunning() {
  if (status_.state != SystemBootState::kBooting) {
    return RejectInvalidTransition();
  }
  status_.state = SystemBootState::kRunning;
  return true;
}

void SystemBootController::Fail(SystemBootError error) {
  status_.state = SystemBootState::kFailed;
  status_.error =
      error == SystemBootError::kNone ? SystemBootError::kInvalidTransition
                                      : error;
}

void SystemBootController::Reset() {
  status_ = {};
  source_path_.clear();
}

bool SystemBootController::RejectInvalidTransition() {
  Fail(SystemBootError::kInvalidTransition);
  return false;
}

}  // namespace kernel
}  // namespace xe
