/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "distributed_ue_test.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const std::string NO_FAILED_EXTRAINFO = "NULL";
constexpr int32_t ONE = 1;

}

void DmsUETest::SetUpTestCase()
{
    DTEST_LOG << "DmsUETest::SetUpTestCase" << std::endl;
    netAdapterMock_ = std::make_shared<DnetworkAdapterMock>();
    IDnetworkAdapter::netAdapter = netAdapterMock_;
}

void DmsUETest::TearDownTestCase()
{
    DTEST_LOG << "DmsUETest::TearDownTestCase" << std::endl;
    IDnetworkAdapter::netAdapter = nullptr;
    netAdapterMock_ = nullptr;
}

void DmsUETest::TearDown()
{
    DTEST_LOG << "DmsUETest::TearDown" << std::endl;
}

void DmsUETest::SetUp()
{
    DTEST_LOG << "DmsUETest::SetUp" << std::endl;
}

/**
 * @tc.name: TriggerDmsContinue_001
 * @tc.desc: check TriggerDmsContinue
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, TriggerDmsContinue_001, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest TriggerDmsContinue_001 begin" << std::endl;
    std::string bundleName;
    std::string abilityName;
    std::string networkId;
    bool ret = DmsUE::GetInstance().TriggerDmsContinue(bundleName, abilityName, networkId, ONE);
    ret = DmsUE::GetInstance().DmsContinueComplete(bundleName, abilityName, networkId, ONE);
    ret = DmsUE::GetInstance().OriginalSwitchState(true, ONE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest TriggerDmsContinue_001 end" << std::endl;
}

/**
 * @tc.name: ChangedSwitchState_001
 * @tc.desc: check ChangedSwitchState
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ChangedSwitchState_001, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ChangedSwitchState_001 begin" << std::endl;
    bool ret = DmsUE::GetInstance().ChangedSwitchState(true, ONE);
    ret = DmsUE::GetInstance().ChangedSwitchState(true, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest ChangedSwitchState_001 end" << std::endl;
}

/**
 * @tc.name: ConvertErrCodeToStr_001
 * @tc.desc: check ConvertErrCodeToStr
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ConvertErrCodeToStr_001, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_001 begin" << std::endl;
    std::string ret = DmsUE::GetInstance().ConvertErrCodeToStr(ERR_OK);
    EXPECT_EQ(ret, NO_FAILED_EXTRAINFO);

    ret = DmsUE::GetInstance().ConvertErrCodeToStr(INVALID_PARAMETERS_ERR);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(INVALID_REMOTE_PARAMETERS_ERR);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(DMS_START_CONTROL_PERMISSION_DENIED);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(NO_MISSION_INFO_FOR_MISSION_ID);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(OPERATION_DEVICE_NOT_INITIATOR_OR_TARGET);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(CONTINUE_ALREADY_IN_PROGRESS);
    EXPECT_NE(ret, "");
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_001 end" << std::endl;
}

/**
 * @tc.name: ConvertErrCodeToStr_002
 * @tc.desc: check ConvertErrCodeToStr
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ConvertErrCodeToStr_002, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_002 begin" << std::endl;
    std::string ret = DmsUE::GetInstance().ConvertErrCodeToStr(MISSION_FOR_CONTINUING_IS_NOT_ALIVE);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(CONTINUE_SEND_EVENT_FAILED);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(CONTINUE_STATE_MACHINE_INVALID_STATE);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(CONTINUE_SESSION_SHUTDOWN);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(CONTINUE_CALL_CONTINUE_ABILITY_FAILED);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(CONTINUE_CALL_START_ABILITY_FAILED);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(CONTINUE_SINK_ABILITY_TERMINATED);
    EXPECT_NE(ret, "");
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(DMS_CONNECT_APPLY_REJECT_FAILED);
    EXPECT_NE(ret, "");
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_002 end" << std::endl;
}

/**
 * @tc.name: GetLocalDeviceType_001
 * @tc.desc: test GetLocalDeviceType when GetLocalBasicInfo fails
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, GetLocalDeviceType_001, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest GetLocalDeviceType_001 begin" << std::endl;
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    int32_t ret = DmsUE::GetInstance().GetLocalDeviceType();
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsUETest GetLocalDeviceType_001 end" << std::endl;
}

/**
 * @tc.name: GetLocalDeviceType_002
 * @tc.desc: test GetLocalDeviceType when GetLocalBasicInfo succeeds
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, GetLocalDeviceType_002, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest GetLocalDeviceType_002 begin" << std::endl;
    constexpr int32_t EXPECTED_DEVICE_TYPE = 1;
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_))
        .WillOnce([](DistributedHardware::DmDeviceInfo& info) {
            info.deviceTypeId = static_cast<decltype(info.deviceTypeId)>(EXPECTED_DEVICE_TYPE);
            return true;
        });
    int32_t ret = DmsUE::GetInstance().GetLocalDeviceType();
    EXPECT_EQ(ret, EXPECTED_DEVICE_TYPE);
    DTEST_LOG << "DmsUETest GetLocalDeviceType_002 end" << std::endl;
}

/**
 * @tc.name: ContinuationMessage_001
 * @tc.desc: test ContinuationMessage when errCode is ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ContinuationMessage_001, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ContinuationMessage_001 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string sinkNetworkId = "sinkNetworkId";
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().ContinuationMessage(bundleName, sinkNetworkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest ContinuationMessage_001 end" << std::endl;
}

/**
 * @tc.name: ContinuationMessage_002
 * @tc.desc: test ContinuationMessage when errCode is not ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ContinuationMessage_002, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ContinuationMessage_002 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string sinkNetworkId = "sinkNetworkId";
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().ContinuationMessage(bundleName, sinkNetworkId, INVALID_PARAMETERS_ERR);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest ContinuationMessage_002 end" << std::endl;
}

/**
 * @tc.name: AccidentalContinuation_001
 * @tc.desc: test AccidentalContinuation when errCode is ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, AccidentalContinuation_001, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest AccidentalContinuation_001 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string sourceNetworkId = "sourceNetworkId";
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().AccidentalContinuation(1000, bundleName, sourceNetworkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest AccidentalContinuation_001 end" << std::endl;
}

/**
 * @tc.name: AccidentalContinuation_002
 * @tc.desc: test AccidentalContinuation when errCode is not ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, AccidentalContinuation_002, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest AccidentalContinuation_002 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string sourceNetworkId = "sourceNetworkId";
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().AccidentalContinuation(1000, bundleName, sourceNetworkId,
        INVALID_PARAMETERS_ERR);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest AccidentalContinuation_002 end" << std::endl;
}

/**
 * @tc.name: NotifyDockShowIcon_001
 * @tc.desc: test NotifyDockShowIcon when errCode is ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, NotifyDockShowIcon_001, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest NotifyDockShowIcon_001 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string abilityName = "MainAbility";
    std::string networkId = "networkId";
    bool ret = DmsUE::GetInstance().NotifyDockShowIcon(bundleName, abilityName, networkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest NotifyDockShowIcon_001 end" << std::endl;
}

/**
 * @tc.name: NotifyDockShowIcon_002
 * @tc.desc: test NotifyDockShowIcon when errCode is not ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, NotifyDockShowIcon_002, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest NotifyDockShowIcon_002 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string abilityName = "MainAbility";
    std::string networkId = "networkId";
    bool ret = DmsUE::GetInstance().NotifyDockShowIcon(bundleName, abilityName, networkId, ONE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest NotifyDockShowIcon_002 end" << std::endl;
}

/**
 * @tc.name: NotifyDockShowIcon_003
 * @tc.desc: test NotifyDockShowIcon with empty params
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, NotifyDockShowIcon_003, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest NotifyDockShowIcon_003 begin" << std::endl;
    std::string bundleName;
    std::string abilityName;
    std::string networkId;
    bool ret = DmsUE::GetInstance().NotifyDockShowIcon(bundleName, abilityName, networkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest NotifyDockShowIcon_003 end" << std::endl;
}

/**
 * @tc.name: TriggerDmsContinue_002
 * @tc.desc: test TriggerDmsContinue when errCode is ERR_OK with non-empty params
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, TriggerDmsContinue_002, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest TriggerDmsContinue_002 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string abilityName = "MainAbility";
    std::string networkId = "networkId";
    bool ret = DmsUE::GetInstance().TriggerDmsContinue(bundleName, abilityName, networkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest TriggerDmsContinue_002 end" << std::endl;
}

/**
 * @tc.name: TriggerDmsContinue_003
 * @tc.desc: test TriggerDmsContinue with empty params and ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, TriggerDmsContinue_003, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest TriggerDmsContinue_003 begin" << std::endl;
    std::string bundleName;
    std::string abilityName;
    std::string networkId;
    bool ret = DmsUE::GetInstance().TriggerDmsContinue(bundleName, abilityName, networkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest TriggerDmsContinue_003 end" << std::endl;
}

/**
 * @tc.name: TriggerDmsContinue_004
 * @tc.desc: test TriggerDmsContinue with non-empty params and non-zero errCode
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, TriggerDmsContinue_004, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest TriggerDmsContinue_004 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string abilityName = "MainAbility";
    std::string networkId = "networkId";
    bool ret = DmsUE::GetInstance().TriggerDmsContinue(bundleName, abilityName, networkId, ONE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest TriggerDmsContinue_004 end" << std::endl;
}

/**
 * @tc.name: DmsContinueComplete_001
 * @tc.desc: test DmsContinueComplete when errCode is ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, DmsContinueComplete_001, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest DmsContinueComplete_001 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string abilityName = "MainAbility";
    std::string networkId = "networkId";
    bool ret = DmsUE::GetInstance().DmsContinueComplete(bundleName, abilityName, networkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest DmsContinueComplete_001 end" << std::endl;
}

/**
 * @tc.name: DmsContinueComplete_002
 * @tc.desc: test DmsContinueComplete when errCode is not ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, DmsContinueComplete_002, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest DmsContinueComplete_002 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string abilityName = "MainAbility";
    std::string networkId = "networkId";
    bool ret = DmsUE::GetInstance().DmsContinueComplete(bundleName, abilityName, networkId, ONE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest DmsContinueComplete_002 end" << std::endl;
}

/**
 * @tc.name: DmsContinueComplete_003
 * @tc.desc: test DmsContinueComplete with empty params
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, DmsContinueComplete_003, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest DmsContinueComplete_003 begin" << std::endl;
    std::string bundleName;
    std::string abilityName;
    std::string networkId;
    bool ret = DmsUE::GetInstance().DmsContinueComplete(bundleName, abilityName, networkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest DmsContinueComplete_003 end" << std::endl;
}

/**
 * @tc.name: OriginalSwitchState_001
 * @tc.desc: test OriginalSwitchState with isContinueSwitchOn true and ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, OriginalSwitchState_001, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest OriginalSwitchState_001 begin" << std::endl;
    bool ret = DmsUE::GetInstance().OriginalSwitchState(true, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest OriginalSwitchState_001 end" << std::endl;
}

/**
 * @tc.name: OriginalSwitchState_002
 * @tc.desc: test OriginalSwitchState with isContinueSwitchOn false and ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, OriginalSwitchState_002, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest OriginalSwitchState_002 begin" << std::endl;
    bool ret = DmsUE::GetInstance().OriginalSwitchState(false, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest OriginalSwitchState_002 end" << std::endl;
}

/**
 * @tc.name: OriginalSwitchState_003
 * @tc.desc: test OriginalSwitchState with isContinueSwitchOn false and non-zero errCode
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, OriginalSwitchState_003, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest OriginalSwitchState_003 begin" << std::endl;
    bool ret = DmsUE::GetInstance().OriginalSwitchState(false, ONE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest OriginalSwitchState_003 end" << std::endl;
}

/**
 * @tc.name: ChangedSwitchState_002
 * @tc.desc: test ChangedSwitchState with isContinueSwitchOn false and ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ChangedSwitchState_002, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ChangedSwitchState_002 begin" << std::endl;
    bool ret = DmsUE::GetInstance().ChangedSwitchState(false, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest ChangedSwitchState_002 end" << std::endl;
}

/**
 * @tc.name: ChangedSwitchState_003
 * @tc.desc: test ChangedSwitchState with isContinueSwitchOn false and non-zero errCode
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ChangedSwitchState_003, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ChangedSwitchState_003 begin" << std::endl;
    bool ret = DmsUE::GetInstance().ChangedSwitchState(false, ONE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest ChangedSwitchState_003 end" << std::endl;
}

/**
 * @tc.name: AccidentalContinuation_003
 * @tc.desc: test AccidentalContinuation with different appLaunchTime
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, AccidentalContinuation_003, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest AccidentalContinuation_003 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string sourceNetworkId = "sourceNetworkId";
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().AccidentalContinuation(5000, bundleName, sourceNetworkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest AccidentalContinuation_003 end" << std::endl;
}

/**
 * @tc.name: AccidentalContinuation_004
 * @tc.desc: test AccidentalContinuation with empty bundleName
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, AccidentalContinuation_004, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest AccidentalContinuation_004 begin" << std::endl;
    std::string bundleName;
    std::string sourceNetworkId;
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().AccidentalContinuation(0, bundleName, sourceNetworkId, ONE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest AccidentalContinuation_004 end" << std::endl;
}

/**
 * @tc.name: ContinuationMessage_003
 * @tc.desc: test ContinuationMessage with empty params and ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ContinuationMessage_003, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ContinuationMessage_003 begin" << std::endl;
    std::string bundleName;
    std::string sinkNetworkId;
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().ContinuationMessage(bundleName, sinkNetworkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest ContinuationMessage_003 end" << std::endl;
}

/**
 * @tc.name: ContinuationMessage_004
 * @tc.desc: test ContinuationMessage with non-empty params and different errCode
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ContinuationMessage_004, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ContinuationMessage_004 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string sinkNetworkId = "sinkNetworkId";
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().ContinuationMessage(bundleName, sinkNetworkId, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest ContinuationMessage_004 end" << std::endl;
}

/**
 * @tc.name: GetDeviceTypeByNetworkId_001
 * @tc.desc: test GetDeviceTypeByNetworkId with empty networkId
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, GetDeviceTypeByNetworkId_001, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest GetDeviceTypeByNetworkId_001 begin" << std::endl;
    std::string networkId;
    int32_t ret = DmsUE::GetInstance().GetDeviceTypeByNetworkId(networkId);
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsUETest GetDeviceTypeByNetworkId_001 end" << std::endl;
}

/**
 * @tc.name: GetDeviceTypeByNetworkId_002
 * @tc.desc: test GetDeviceTypeByNetworkId with non-empty networkId
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, GetDeviceTypeByNetworkId_002, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest GetDeviceTypeByNetworkId_002 begin" << std::endl;
    std::string networkId = "testNetworkId";
    int32_t ret = DmsUE::GetInstance().GetDeviceTypeByNetworkId(networkId);
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsUETest GetDeviceTypeByNetworkId_002 end" << std::endl;
}

/**
 * @tc.name: ConvertErrCodeToStr_003
 * @tc.desc: test ConvertErrCodeToStr with unknown error code (default case)
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ConvertErrCodeToStr_003, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_003 begin" << std::endl;
    std::string ret = DmsUE::GetInstance().ConvertErrCodeToStr(999999);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret, NO_FAILED_EXTRAINFO);
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_003 end" << std::endl;
}

/**
 * @tc.name: ConvertErrCodeToStr_004
 * @tc.desc: test ConvertErrCodeToStr with negative error code
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ConvertErrCodeToStr_004, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_004 begin" << std::endl;
    std::string ret = DmsUE::GetInstance().ConvertErrCodeToStr(-1);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret, NO_FAILED_EXTRAINFO);
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_004 end" << std::endl;
}

/**
 * @tc.name: ConvertErrCodeToStr_005
 * @tc.desc: test ConvertErrCodeToStr with zero error code
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ConvertErrCodeToStr_005, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_005 begin" << std::endl;
    std::string ret = DmsUE::GetInstance().ConvertErrCodeToStr(ERR_OK);
    EXPECT_EQ(ret, NO_FAILED_EXTRAINFO);
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_005 end" << std::endl;
}

/**
 * @tc.name: GetLocalDeviceType_003
 * @tc.desc: test GetLocalDeviceType when GetLocalBasicInfo succeeds with device type 2
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, GetLocalDeviceType_003, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest GetLocalDeviceType_003 begin" << std::endl;
    constexpr int32_t EXPECTED_DEVICE_TYPE = 2;
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_))
        .WillOnce([](DistributedHardware::DmDeviceInfo& info) {
            info.deviceTypeId = static_cast<decltype(info.deviceTypeId)>(EXPECTED_DEVICE_TYPE);
            return true;
        });
    int32_t ret = DmsUE::GetInstance().GetLocalDeviceType();
    EXPECT_EQ(ret, EXPECTED_DEVICE_TYPE);
    DTEST_LOG << "DmsUETest GetLocalDeviceType_003 end" << std::endl;
}

/**
 * @tc.name: GetLocalDeviceType_004
 * @tc.desc: test GetLocalDeviceType when GetLocalBasicInfo succeeds with device type 0
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, GetLocalDeviceType_004, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest GetLocalDeviceType_004 begin" << std::endl;
    constexpr int32_t EXPECTED_DEVICE_TYPE = 0;
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_))
        .WillOnce([](DistributedHardware::DmDeviceInfo& info) {
            info.deviceTypeId = static_cast<decltype(info.deviceTypeId)>(EXPECTED_DEVICE_TYPE);
            return true;
        });
    int32_t ret = DmsUE::GetInstance().GetLocalDeviceType();
    EXPECT_EQ(ret, EXPECTED_DEVICE_TYPE);
    DTEST_LOG << "DmsUETest GetLocalDeviceType_004 end" << std::endl;
}

/**
 * @tc.name: NotifyDockShowIcon_004
 * @tc.desc: test NotifyDockShowIcon with long strings
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, NotifyDockShowIcon_004, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest NotifyDockShowIcon_004 begin" << std::endl;
    std::string longStr(100, 'x');
    bool ret = DmsUE::GetInstance().NotifyDockShowIcon(longStr, longStr, longStr, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest NotifyDockShowIcon_004 end" << std::endl;
}

/**
 * @tc.name: TriggerDmsContinue_005
 * @tc.desc: test TriggerDmsContinue with special characters
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, TriggerDmsContinue_005, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest TriggerDmsContinue_005 begin" << std::endl;
    bool ret = DmsUE::GetInstance().TriggerDmsContinue("test@bundle", "Main#Ability", "net$id", ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest TriggerDmsContinue_005 end" << std::endl;
}

/**
 * @tc.name: DmsContinueComplete_004
 * @tc.desc: test DmsContinueComplete with long strings
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, DmsContinueComplete_004, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest DmsContinueComplete_004 begin" << std::endl;
    std::string longStr(100, 'y');
    bool ret = DmsUE::GetInstance().DmsContinueComplete(longStr, longStr, longStr, ONE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest DmsContinueComplete_004 end" << std::endl;
}

/**
 * @tc.name: OriginalSwitchState_004
 * @tc.desc: test OriginalSwitchState with true and non-zero errCode
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, OriginalSwitchState_004, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest OriginalSwitchState_004 begin" << std::endl;
    bool ret = DmsUE::GetInstance().OriginalSwitchState(true, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest OriginalSwitchState_004 end" << std::endl;
}

/**
 * @tc.name: ChangedSwitchState_004
 * @tc.desc: test ChangedSwitchState with true and large errCode
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ChangedSwitchState_004, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ChangedSwitchState_004 begin" << std::endl;
    bool ret = DmsUE::GetInstance().ChangedSwitchState(true, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest ChangedSwitchState_004 end" << std::endl;
}

/**
 * @tc.name: AccidentalContinuation_005
 * @tc.desc: test AccidentalContinuation with negative appLaunchTime
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, AccidentalContinuation_005, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest AccidentalContinuation_005 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string sourceNetworkId = "sourceNetworkId";
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().AccidentalContinuation(-1, bundleName, sourceNetworkId, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest AccidentalContinuation_005 end" << std::endl;
}

/**
 * @tc.name: AccidentalContinuation_006
 * @tc.desc: test AccidentalContinuation with very large appLaunchTime
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, AccidentalContinuation_006, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest AccidentalContinuation_006 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string sourceNetworkId = "sourceNetworkId";
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().AccidentalContinuation(999999999, bundleName, sourceNetworkId, ONE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest AccidentalContinuation_006 end" << std::endl;
}

/**
 * @tc.name: ContinuationMessage_005
 * @tc.desc: test ContinuationMessage with long strings
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ContinuationMessage_005, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ContinuationMessage_005 begin" << std::endl;
    std::string longStr(100, 'z');
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_)).WillOnce(Return(false));
    bool ret = DmsUE::GetInstance().ContinuationMessage(longStr, longStr, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest ContinuationMessage_005 end" << std::endl;
}

/**
 * @tc.name: GetDeviceTypeByNetworkId_003
 * @tc.desc: test GetDeviceTypeByNetworkId with long networkId
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, GetDeviceTypeByNetworkId_003, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest GetDeviceTypeByNetworkId_003 begin" << std::endl;
    std::string longNetworkId(100, 'n');
    int32_t ret = DmsUE::GetInstance().GetDeviceTypeByNetworkId(longNetworkId);
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsUETest GetDeviceTypeByNetworkId_003 end" << std::endl;
}

/**
 * @tc.name: ConvertErrCodeToStr_006
 * @tc.desc: test ConvertErrCodeToStr with various specific error codes
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, ConvertErrCodeToStr_006, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_006 begin" << std::endl;
    std::string ret = DmsUE::GetInstance().ConvertErrCodeToStr(INVALID_PARAMETERS_ERR);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret, NO_FAILED_EXTRAINFO);
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(NO_MISSION_INFO_FOR_MISSION_ID);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret, NO_FAILED_EXTRAINFO);
    ret = DmsUE::GetInstance().ConvertErrCodeToStr(CONTINUE_SESSION_SHUTDOWN);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret, NO_FAILED_EXTRAINFO);
    DTEST_LOG << "DmsUETest ConvertErrCodeToStr_006 end" << std::endl;
}

/**
 * @tc.name: GetLocalDeviceType_005
 * @tc.desc: test GetLocalDeviceType when GetLocalBasicInfo succeeds with device type 3
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, GetLocalDeviceType_005, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest GetLocalDeviceType_005 begin" << std::endl;
    constexpr int32_t EXPECTED_DEVICE_TYPE = 3;
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_))
        .WillOnce([](DistributedHardware::DmDeviceInfo& info) {
            info.deviceTypeId = static_cast<decltype(info.deviceTypeId)>(EXPECTED_DEVICE_TYPE);
            return true;
        });
    int32_t ret = DmsUE::GetInstance().GetLocalDeviceType();
    EXPECT_EQ(ret, EXPECTED_DEVICE_TYPE);
    DTEST_LOG << "DmsUETest GetLocalDeviceType_005 end" << std::endl;
}

/**
 * @tc.name: GetLocalDeviceType_006
 * @tc.desc: test GetLocalDeviceType when GetLocalBasicInfo succeeds with large device type
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, GetLocalDeviceType_006, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest GetLocalDeviceType_006 begin" << std::endl;
    constexpr int32_t EXPECTED_DEVICE_TYPE = 100;
    EXPECT_CALL(*netAdapterMock_, GetLocalBasicInfo(_))
        .WillOnce([](DistributedHardware::DmDeviceInfo& info) {
            info.deviceTypeId = static_cast<decltype(info.deviceTypeId)>(EXPECTED_DEVICE_TYPE);
            return true;
        });
    int32_t ret = DmsUE::GetInstance().GetLocalDeviceType();
    EXPECT_EQ(ret, EXPECTED_DEVICE_TYPE);
    DTEST_LOG << "DmsUETest GetLocalDeviceType_006 end" << std::endl;
}

/**
 * @tc.name: NotifyDockShowIcon_005
 * @tc.desc: test NotifyDockShowIcon with special characters
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, NotifyDockShowIcon_005, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest NotifyDockShowIcon_005 begin" << std::endl;
    bool ret = DmsUE::GetInstance().NotifyDockShowIcon("test@bundle", "Main#Ability", "net$id", ONE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest NotifyDockShowIcon_005 end" << std::endl;
}

/**
 * @tc.name: TriggerDmsContinue_006
 * @tc.desc: test TriggerDmsContinue with negative errCode
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, TriggerDmsContinue_006, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest TriggerDmsContinue_006 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string abilityName = "MainAbility";
    std::string networkId = "networkId";
    bool ret = DmsUE::GetInstance().TriggerDmsContinue(bundleName, abilityName, networkId, -1);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest TriggerDmsContinue_006 end" << std::endl;
}

/**
 * @tc.name: DmsContinueComplete_005
 * @tc.desc: test DmsContinueComplete with negative errCode
 * @tc.type: FUNC
 */
HWTEST_F(DmsUETest, DmsContinueComplete_005, TestSize.Level3)
{
    DTEST_LOG << "DmsUETest DmsContinueComplete_005 begin" << std::endl;
    std::string bundleName = "com.test.bundle";
    std::string abilityName = "MainAbility";
    std::string networkId = "networkId";
    bool ret = DmsUE::GetInstance().DmsContinueComplete(bundleName, abilityName, networkId, -1);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsUETest DmsContinueComplete_005 end" << std::endl;
}
}
}