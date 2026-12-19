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

}  // namespace

TEST_CASE("System boot controller validates a non-empty regular file",
          "[system_boot]") {
  const auto source = MakeTemporaryPath();
  {
    std::ofstream stream(source, std::ios::binary);
    REQUIRE(stream.good());
    stream.put('x');
    REQUIRE(stream.good());
  }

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
  const auto source = MakeTemporaryPath();
  {
    std::ofstream stream(source, std::ios::binary);
    REQUIRE(stream.good());
    stream.put('x');
  }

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

}  // namespace test
}  // namespace kernel
}  // namespace xe
