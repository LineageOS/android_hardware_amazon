/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "AmazonPen.h"

#define LOG_TAG "AmazonPen"

#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/parseint.h>
#include <android-base/strings.h>

using ::android::base::ParseInt;
using ::android::base::ReadFileToString;
using ::android::base::Split;

namespace aidl {
namespace vendor {
namespace lineage {
namespace accessories {

AmazonPen::AmazonPen()
    : mListener(kUeventMatch, [this](const UeventListener::Environment& environment) {
          std::lock_guard lock(mMutex);
          updateLocked(environment);
      }) {
    updateAccessoryInfo([](AccessoryInfo& info) {
        info = {
                .id = kId,
                .type = AccessoryType::ACTIVE_PEN,
                .supportsToggling = false,
                .status = AccessoryStatus::DISCONNECTED,
                .dataLinkInfo = std::nullopt,
                .displayName = kDisplayName,
                .batteryInfo = std::nullopt,
                .firmwareVersion = std::nullopt,
        };
    });

    std::lock_guard lock(mMutex);
    mListener.start();
    updateLocked(readEnvironment());
}

::ndk::ScopedAStatus AmazonPen::setEnabled(bool /*enabled*/) {
    return ::ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}

UeventListener::Environment AmazonPen::readEnvironment() {
    std::string content;
    if (!ReadFileToString(kUeventPath, &content)) {
        PLOG(ERROR) << "Failed to read " << kUeventPath;
        return {};
    }

    UeventListener::Environment environment;
    for (const auto& line : Split(content, "\n")) {
        size_t separator = line.find('=');
        if (separator != std::string::npos) {
            environment[line.substr(0, separator)] = line.substr(separator + 1);
        }
    }
    return environment;
}

void AmazonPen::updateLocked(const UeventListener::Environment& environment) {
    auto level = environment.find(kLevelKey);
    int levelPercentage;
    if (level == environment.end() || !ParseInt(level->second, &levelPercentage, 1, kMaxLevel)) {
        return;
    }

    auto firmwareVersion = environment.find(kFirmwareVersionKey);

    updateAccessoryInfo([&](AccessoryInfo& info) {
        info.status = AccessoryStatus::ENABLED;
        info.batteryInfo = BatteryInfo{
                .status = BatteryStatus::DISCHARGING,
                .levelPercentage = levelPercentage,
        };
        if (firmwareVersion != environment.end()) {
            info.firmwareVersion = firmwareVersion->second;
        }
    });
}

}  // namespace accessories
}  // namespace lineage
}  // namespace vendor
}  // namespace aidl
