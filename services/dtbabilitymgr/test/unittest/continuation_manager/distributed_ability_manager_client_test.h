/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef DISTRIBUTED_ABILITY_MANAGER_CLIENT_TEST_H
#define DISTRIBUTED_ABILITY_MANAGER_CLIENT_TEST_H

#include "gtest/gtest.h"

#include "distributed_ability_manager_client.h"
#include "continuation_extra_params.h"
#include "dtbschedmgr_log.h"
#include "device_selection_notifier_stub.h"

namespace OHOS {
namespace DistributedSchedule {
class DistributedAbilityManagerClientTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

class DeviceSelectionNotifierClientTestImpl : public DeviceSelectionNotifierStub {
public:
    DeviceSelectionNotifierClientTestImpl() = default;
    ~DeviceSelectionNotifierClientTestImpl() = default;
    void OnDeviceConnect(const std::vector<ContinuationResult>& continuationResults) override {}
    void OnDeviceDisconnect(const std::vector<ContinuationResult>& continuationResults) override {}
};
} // namespace DistributedSchedule
} // namespace OHOS
#endif // DISTRIBUTED_ABILITY_MANAGER_CLIENT_TEST_H
