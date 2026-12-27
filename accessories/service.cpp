/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <aidl/vendor/lineage/accessories/Accessories.h>
#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

#include "AmazonPen.h"

using ::aidl::vendor::lineage::accessories::Accessories;
using ::aidl::vendor::lineage::accessories::AmazonPen;

class AmazonAccessories : public Accessories {
  public:
    AmazonAccessories() { addAccessory(::ndk::SharedRefBase::make<AmazonPen>()); }
};

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(0);
    std::shared_ptr<AmazonAccessories> accessories =
            ::ndk::SharedRefBase::make<AmazonAccessories>();

    const std::string instance = std::string(AmazonAccessories::descriptor) + "/default";
    binder_status_t status =
            AServiceManager_addService(accessories->asBinder().get(), instance.c_str());
    CHECK_EQ(status, STATUS_OK);

    ABinderProcess_joinThreadPool();

    return EXIT_FAILURE;
}
