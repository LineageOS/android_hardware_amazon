/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <aidl/vendor/lineage/accessories/Accessory.h>
#include <aidl/vendor/lineage/accessories/UeventListener.h>

#include <mutex>

namespace aidl {
namespace vendor {
namespace lineage {
namespace accessories {

class AmazonPen : public Accessory {
  public:
    AmazonPen();

    ::ndk::ScopedAStatus setEnabled(bool enabled) override;

  private:
    static constexpr const char* kUeventMatch = "DEVPATH=/devices/virtual/stylus_uevent/stylus_dev";
    static constexpr const char* kUeventPath =
            "/sys/devices/virtual/stylus_uevent/stylus_dev/uevent";

    static constexpr const char* kLevelKey = "STYLUS_LEVEL";
    static constexpr const char* kFirmwareVersionKey = "STYLUS_FW_VERSION";

    static constexpr const char* kId = "active_pen:internal:1";
    static constexpr const char* kDisplayName = "Stylus Pen";

    static constexpr int kMaxLevel = 100;

    static UeventListener::Environment readEnvironment();

    void updateLocked(const UeventListener::Environment& environment);

    std::mutex mMutex;
    UeventListener mListener;
};

}  // namespace accessories
}  // namespace lineage
}  // namespace vendor
}  // namespace aidl
