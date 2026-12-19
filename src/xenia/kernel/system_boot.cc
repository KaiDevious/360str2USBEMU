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

#include <system_error>

namespace xe {
namespace kernel {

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

  const std::uintmax_t source_size = std::filesystem::file_size(source_path_, error);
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
