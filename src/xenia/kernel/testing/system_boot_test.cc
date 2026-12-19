/**
 ******************************************************************************
 * 360str2EMU System Boot Foundation Tests                                    *
 * Copyright (c) 2026 360str2EMU contributors.                               *
 ******************************************************************************
 */

#include "xenia/kernel/system_boot.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>

#include "third_party/catch/include/catch.hpp"

namespace xe {
namespace kernel {
namespace test {

namespace {

std::filesystem::path MakeTemporaryPath() {
  const auto ticks =
      std::chrono::steady_clock::now().time_since_epoch().count();
  return std::filesystem::temp_directory_path() /
         ("360str2-system-boot-" + std::to_string(ticks));
}

std::filesystem::path MakeNonEmptyFile() {
  const auto path = MakeTemporaryPath();
  std::ofstream stream(path, std::ios::binary);
  REQUIRE(stream.good());
  stream.put('x');
  REQUIRE(stream.good());
  return path;
}

}  // namespace

TEST_CASE("System boot controller validates a non-empty regular file",
          "[system_boot]") {
  const auto source = MakeNonEmptyFile();

  SystemBootController controller;
  REQUIRE(controller.status().state == SystemBootState::kIdle);
  REQUIRE(controller.ValidateSource(source));
  REQUIRE(controller.status().state == SystemBootState::kReady);
  REQUIRE(controller.status().error == SystemBootError::kNone);
  REQUIRE(controller.source_path() == source);

  std::filesystem::remove(source);
}

TEST_CASE("System boot controller reports source validation failures",
          "[system_boot]") {
  SECTION("Missing source argument") {
    SystemBootController controller;
    REQUIRE_FALSE(controller.ValidateSource({}));
    REQUIRE(controller.status().state == SystemBootState::kFailed);
    REQUIRE(controller.status().error == SystemBootError::kMissingSource);
  }

  SECTION("Nonexistent source") {
    SystemBootController controller;
    REQUIRE_FALSE(controller.ValidateSource(MakeTemporaryPath()));
    REQUIRE(controller.status().error == SystemBootError::kSourceNotFound);
  }

  SECTION("Empty source file") {
    const auto source = MakeTemporaryPath();
    {
      std::ofstream stream(source, std::ios::binary);
      REQUIRE(stream.good());
    }

    SystemBootController controller;
    REQUIRE_FALSE(controller.ValidateSource(source));
    REQUIRE(controller.status().error == SystemBootError::kSourceEmpty);
    std::filesystem::remove(source);
  }

  SECTION("Directory instead of a file") {
    const auto source = MakeTemporaryPath();
    REQUIRE(std::filesystem::create_directory(source));

    SystemBootController controller;
    REQUIRE_FALSE(controller.ValidateSource(source));
    REQUIRE(controller.status().error ==
            SystemBootError::kSourceNotRegularFile);
    std::filesystem::remove(source);
  }
}

TEST_CASE("System boot controller enforces lifecycle transitions",
          "[system_boot]") {
  const auto source = MakeNonEmptyFile();

  SystemBootController controller;
  REQUIRE(controller.ValidateSource(source));
  REQUIRE(controller.BeginBoot());
  REQUIRE(controller.status().state == SystemBootState::kBooting);
  REQUIRE(controller.MarkRunning());
  REQUIRE(controller.status().state == SystemBootState::kRunning);

  controller.Reset();
  REQUIRE(controller.status().state == SystemBootState::kIdle);
  REQUIRE(controller.status().error == SystemBootError::kNone);
  REQUIRE(controller.source_path().empty());

  std::filesystem::remove(source);
}

TEST_CASE("System boot controller rejects invalid transitions",
          "[system_boot]") {
  SystemBootController controller;
  REQUIRE_FALSE(controller.BeginBoot());
  REQUIRE(controller.status().state == SystemBootState::kFailed);
  REQUIRE(controller.status().error == SystemBootError::kInvalidTransition);
}

TEST_CASE("System boot device plan accepts read-only file and directory specs",
          "[system_boot]") {
  const auto file = MakeNonEmptyFile();
  const auto directory = MakeTemporaryPath();
  REQUIRE(std::filesystem::create_directory(directory));

  SystemBootDevicePlan plan;
  REQUIRE(plan.AddReadOnlyDevice(SystemBootDeviceType::kDiscImage,
                                 "\\Device\\Cdrom0", file));
  REQUIRE(plan.AddReadOnlyDevice(SystemBootDeviceType::kHostDirectory,
                                 "\\Device\\Harddisk0\\Partition1",
                                 directory));
  REQUIRE(plan.devices().size() == 2);
  REQUIRE(plan.devices()[0].read_only);
  REQUIRE(plan.devices()[1].read_only);
  REQUIRE(plan.last_error() == SystemBootDeviceError::kNone);

  plan.Clear();
  REQUIRE(plan.devices().empty());
  REQUIRE(plan.last_error() == SystemBootDeviceError::kNone);

  std::filesystem::remove(file);
  std::filesystem::remove(directory);
}

TEST_CASE("System boot device plan rejects invalid and duplicate mounts",
          "[system_boot]") {
  const auto file = MakeNonEmptyFile();
  SystemBootDevicePlan plan;

  REQUIRE_FALSE(plan.AddReadOnlyDevice(SystemBootDeviceType::kDiscImage, "",
                                       file));
  REQUIRE(plan.last_error() == SystemBootDeviceError::kMissingMountPath);

  REQUIRE_FALSE(plan.AddReadOnlyDevice(SystemBootDeviceType::kDiscImage,
                                       "Device\\Cdrom0", file));
  REQUIRE(plan.last_error() == SystemBootDeviceError::kInvalidMountPath);

  REQUIRE_FALSE(plan.AddReadOnlyDevice(SystemBootDeviceType::kDiscImage,
                                       "\\Device\\Bad\\..\\Mount",
                                       file));
  REQUIRE(plan.last_error() == SystemBootDeviceError::kInvalidMountPath);

  REQUIRE(plan.AddReadOnlyDevice(SystemBootDeviceType::kDiscImage,
                                 "\\Device\\Cdrom0", file));
  REQUIRE_FALSE(plan.AddReadOnlyDevice(SystemBootDeviceType::kStfsContainer,
                                       "\\device\\cdrom0", file));
  REQUIRE(plan.last_error() == SystemBootDeviceError::kDuplicateMountPath);

  std::filesystem::remove(file);
}

TEST_CASE("System boot device plan rejects missing or mismatched backing paths",
          "[system_boot]") {
  const auto file = MakeNonEmptyFile();
  const auto directory = MakeTemporaryPath();
  REQUIRE(std::filesystem::create_directory(directory));

  SystemBootDevicePlan plan;
  REQUIRE_FALSE(plan.AddReadOnlyDevice(SystemBootDeviceType::kDiscImage,
                                       "\\Device\\Cdrom0", {}));
  REQUIRE(plan.last_error() == SystemBootDeviceError::kMissingBackingPath);

  REQUIRE_FALSE(plan.AddReadOnlyDevice(SystemBootDeviceType::kDiscImage,
                                       "\\Device\\Cdrom0",
                                       MakeTemporaryPath()));
  REQUIRE(plan.last_error() == SystemBootDeviceError::kBackingPathNotFound);

  REQUIRE_FALSE(plan.AddReadOnlyDevice(SystemBootDeviceType::kDiscImage,
                                       "\\Device\\Cdrom0", directory));
  REQUIRE(plan.last_error() == SystemBootDeviceError::kBackingPathWrongType);

  REQUIRE_FALSE(plan.AddReadOnlyDevice(SystemBootDeviceType::kHostDirectory,
                                       "\\Device\\Data", file));
  REQUIRE(plan.last_error() == SystemBootDeviceError::kBackingPathWrongType);

  std::filesystem::remove(file);
  std::filesystem::remove(directory);
}

}  // namespace test
}  // namespace kernel
}  // namespace xe
