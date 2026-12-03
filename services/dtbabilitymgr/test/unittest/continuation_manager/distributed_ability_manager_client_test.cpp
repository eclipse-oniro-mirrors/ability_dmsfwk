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

#include "distributed_ability_manager_client_test.h"

#include "distributed_sched_test_util.h"
#include "errors.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const std::string TEST_DEVICE_ID = "test deviceId";
const std::string EMPTY_DEVICE_ID = "";
const std::string CALLBACK_TYPE1 = "deviceSelected";
const std::string CALLBACK_TYPE2 = "deviceUnselected";
const std::string INVALID_CALLBACK_TYPE = "deviceCancel";
const std::string EMPTY_CALLBACK_TYPE = "";
constexpr int32_t UNREGISTER_TOKEN = 10000;
}

void DistributedAbilityManagerClientTest::SetUpTestCase()
{
    DTEST_LOG << "DistributedAbilityManagerClientTest::SetUpTestCase" << std::endl;
}

void DistributedAbilityManagerClientTest::TearDownTestCase()
{
    DTEST_LOG << "DistributedAbilityManagerClientTest::TearDownTestCase" << std::endl;
}

void DistributedAbilityManagerClientTest::SetUp()
{
    DTEST_LOG << "DistributedAbilityManagerClientTest::SetUp" << std::endl;
}

void DistributedAbilityManagerClientTest::TearDown()
{
    DTEST_LOG << "DistributedAbilityManagerClientTest::TearDown" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_001
 * @tc.desc: test Register with nullptr continuationExtraParams
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_001, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_001 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    int32_t result = DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    EXPECT_EQ(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_001 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_002
 * @tc.desc: test Register with valid continuationExtraParams
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_002, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_002 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    std::shared_ptr<ContinuationExtraParams> continuationExtraParams =
        std::make_shared<ContinuationExtraParams>();
    int32_t token = -1;
    int32_t result = DistributedAbilityManagerClient::GetInstance().Register(continuationExtraParams, token);
    EXPECT_EQ(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_002 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_003
 * @tc.desc: test Unregister with valid token
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_003, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_003 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    int32_t result = DistributedAbilityManagerClient::GetInstance().Unregister(token);
    EXPECT_EQ(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_003 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_004
 * @tc.desc: test Unregister with invalid token
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_004, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_004 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t result = DistributedAbilityManagerClient::GetInstance().Unregister(UNREGISTER_TOKEN);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_004 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_005
 * @tc.desc: test RegisterDeviceSelectionCallback with valid params
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_005, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_005 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    sptr<DeviceSelectionNotifierClientTestImpl> notifier(new DeviceSelectionNotifierClientTestImpl());
    int32_t result = DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1, notifier);
    EXPECT_EQ(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_005 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_006
 * @tc.desc: test RegisterDeviceSelectionCallback with empty cbType
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_006, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_006 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    sptr<DeviceSelectionNotifierClientTestImpl> notifier(new DeviceSelectionNotifierClientTestImpl());
    int32_t result = DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, EMPTY_CALLBACK_TYPE, notifier);
    EXPECT_EQ(INVALID_PARAMETERS_ERR, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_006 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_007
 * @tc.desc: test RegisterDeviceSelectionCallback with nullptr notifier
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_007, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_007 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    sptr<DeviceSelectionNotifierStub> notifier = nullptr;
    int32_t result = DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1, notifier);
    EXPECT_EQ(ERR_NULL_OBJECT, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_007 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_008
 * @tc.desc: test RegisterDeviceSelectionCallback with invalid token
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_008, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_008 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    sptr<DeviceSelectionNotifierClientTestImpl> notifier(new DeviceSelectionNotifierClientTestImpl());
    int32_t result = DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        UNREGISTER_TOKEN, CALLBACK_TYPE1, notifier);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_008 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_009
 * @tc.desc: test UnregisterDeviceSelectionCallback with valid params
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_009, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_009 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    sptr<DeviceSelectionNotifierClientTestImpl> notifier(new DeviceSelectionNotifierClientTestImpl());
    DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1, notifier);
    int32_t result = DistributedAbilityManagerClient::GetInstance().UnregisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1);
    EXPECT_EQ(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_009 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_010
 * @tc.desc: test UnregisterDeviceSelectionCallback with empty cbType
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_010, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_010 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    int32_t result = DistributedAbilityManagerClient::GetInstance().UnregisterDeviceSelectionCallback(
        token, EMPTY_CALLBACK_TYPE);
    EXPECT_EQ(INVALID_PARAMETERS_ERR, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_010 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_011
 * @tc.desc: test UnregisterDeviceSelectionCallback with invalid token
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_011, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_011 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t result = DistributedAbilityManagerClient::GetInstance().UnregisterDeviceSelectionCallback(
        UNREGISTER_TOKEN, CALLBACK_TYPE1);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_011 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_012
 * @tc.desc: test UpdateConnectStatus with valid params
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_012, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_012 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    sptr<DeviceSelectionNotifierClientTestImpl> notifier(new DeviceSelectionNotifierClientTestImpl());
    DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1, notifier);
    int32_t result = DistributedAbilityManagerClient::GetInstance().UpdateConnectStatus(
        token, TEST_DEVICE_ID, DeviceConnectStatus::CONNECTING);
    EXPECT_EQ(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_012 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_013
 * @tc.desc: test UpdateConnectStatus with empty deviceId
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_013, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_013 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    int32_t result = DistributedAbilityManagerClient::GetInstance().UpdateConnectStatus(
        token, EMPTY_DEVICE_ID, DeviceConnectStatus::CONNECTING);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_013 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_014
 * @tc.desc: test UpdateConnectStatus with invalid token
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_014, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_014 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t result = DistributedAbilityManagerClient::GetInstance().UpdateConnectStatus(
        UNREGISTER_TOKEN, TEST_DEVICE_ID, DeviceConnectStatus::CONNECTING);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_014 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_015
 * @tc.desc: test StartDeviceManager with nullptr continuationExtraParams
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_015, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_015 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    int32_t result = DistributedAbilityManagerClient::GetInstance().StartDeviceManager(token);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_015 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_016
 * @tc.desc: test StartDeviceManager with valid continuationExtraParams
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_016, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_016 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    std::shared_ptr<ContinuationExtraParams> continuationExtraParams =
        std::make_shared<ContinuationExtraParams>();
    int32_t result = DistributedAbilityManagerClient::GetInstance().StartDeviceManager(
        token, continuationExtraParams);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_016 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_017
 * @tc.desc: test StartDeviceManager with invalid token
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_017, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_017 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t result = DistributedAbilityManagerClient::GetInstance().StartDeviceManager(UNREGISTER_TOKEN);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_017 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_018
 * @tc.desc: test StartDeviceManager with invalid token and continuationExtraParams
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_018, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_018 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    std::shared_ptr<ContinuationExtraParams> continuationExtraParams =
        std::make_shared<ContinuationExtraParams>();
    int32_t result = DistributedAbilityManagerClient::GetInstance().StartDeviceManager(
        UNREGISTER_TOKEN, continuationExtraParams);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_018 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_019
 * @tc.desc: test StartDeviceManager with nullptr continuationExtraParams and invalid token
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_019, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_019 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    std::shared_ptr<ContinuationExtraParams> continuationExtraParamsNull = nullptr;
    int32_t result = DistributedAbilityManagerClient::GetInstance().StartDeviceManager(
        UNREGISTER_TOKEN, continuationExtraParamsNull);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_019 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_020
 * @tc.desc: test UpdateConnectStatus with different DeviceConnectStatus values
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_020, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_020 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    sptr<DeviceSelectionNotifierClientTestImpl> notifier(new DeviceSelectionNotifierClientTestImpl());
    DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1, notifier);
    int32_t result1 = DistributedAbilityManagerClient::GetInstance().UpdateConnectStatus(
        token, TEST_DEVICE_ID, DeviceConnectStatus::IDLE);
    int32_t result2 = DistributedAbilityManagerClient::GetInstance().UpdateConnectStatus(
        token, TEST_DEVICE_ID, DeviceConnectStatus::CONNECTING);
    int32_t result3 = DistributedAbilityManagerClient::GetInstance().UpdateConnectStatus(
        token, TEST_DEVICE_ID, DeviceConnectStatus::CONNECTED);
    int32_t result4 = DistributedAbilityManagerClient::GetInstance().UpdateConnectStatus(
        token, TEST_DEVICE_ID, DeviceConnectStatus::DISCONNECTING);
    EXPECT_EQ(ERR_OK, result1);
    EXPECT_EQ(ERR_OK, result2);
    EXPECT_EQ(ERR_OK, result3);
    EXPECT_EQ(ERR_OK, result4);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_020 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_021
 * @tc.desc: test RegisterDeviceSelectionCallback with two different callback types
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_021, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_021 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    sptr<DeviceSelectionNotifierClientTestImpl> notifier(new DeviceSelectionNotifierClientTestImpl());
    int32_t result1 = DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1, notifier);
    int32_t result2 = DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE2, notifier);
    EXPECT_EQ(ERR_OK, result1);
    EXPECT_EQ(ERR_OK, result2);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_021 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_022
 * @tc.desc: test UnregisterDeviceSelectionCallback with both callback types
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_022, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_022 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    sptr<DeviceSelectionNotifierClientTestImpl> notifier(new DeviceSelectionNotifierClientTestImpl());
    DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1, notifier);
    DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE2, notifier);
    int32_t result1 = DistributedAbilityManagerClient::GetInstance().UnregisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1);
    int32_t result2 = DistributedAbilityManagerClient::GetInstance().UnregisterDeviceSelectionCallback(
        token, CALLBACK_TYPE2);
    EXPECT_EQ(ERR_OK, result1);
    EXPECT_EQ(ERR_OK, result2);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_022 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_023
 * @tc.desc: test full register-callback-unregister lifecycle
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_023, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_023 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    int32_t regResult = DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    EXPECT_EQ(ERR_OK, regResult);
    sptr<DeviceSelectionNotifierClientTestImpl> notifier(new DeviceSelectionNotifierClientTestImpl());
    int32_t cbResult = DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1, notifier);
    EXPECT_EQ(ERR_OK, cbResult);
    int32_t unregCbResult = DistributedAbilityManagerClient::GetInstance().UnregisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1);
    EXPECT_EQ(ERR_OK, unregCbResult);
    int32_t unregResult = DistributedAbilityManagerClient::GetInstance().Unregister(token);
    EXPECT_EQ(ERR_OK, unregResult);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_023 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_024
 * @tc.desc: test multiple register and unregister in sequence
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_024, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_024 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token1 = -1;
    int32_t token2 = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token1);
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token2);
    EXPECT_EQ(1, token2 - token1);
    int32_t result1 = DistributedAbilityManagerClient::GetInstance().Unregister(token1);
    int32_t result2 = DistributedAbilityManagerClient::GetInstance().Unregister(token2);
    EXPECT_EQ(ERR_OK, result1);
    EXPECT_EQ(ERR_OK, result2);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_024 end" << std::endl;
}

/**
 * @tc.name: DistributedAbilityManagerClientTest_025
 * @tc.desc: test UpdateConnectStatus with invalid connect status
 * @tc.type: FUNC
 */
HWTEST_F(DistributedAbilityManagerClientTest, DistributedAbilityManagerClientTest_025, TestSize.Level1)
{
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_025 begin" << std::endl;
    DistributedSchedUtil::MockPermission();
    int32_t token = -1;
    DistributedAbilityManagerClient::GetInstance().Register(nullptr, token);
    sptr<DeviceSelectionNotifierClientTestImpl> notifier(new DeviceSelectionNotifierClientTestImpl());
    DistributedAbilityManagerClient::GetInstance().RegisterDeviceSelectionCallback(
        token, CALLBACK_TYPE1, notifier);
    int32_t result = DistributedAbilityManagerClient::GetInstance().UpdateConnectStatus(
        token, TEST_DEVICE_ID, static_cast<DeviceConnectStatus>(10));
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DistributedAbilityManagerClientTest DistributedAbilityManagerClientTest_025 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
