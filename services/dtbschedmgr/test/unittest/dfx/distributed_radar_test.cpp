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

#include "distributed_radar_test.h"

#include "dtbschedmgr_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {

namespace {
    const std::string DEVICE_ID = "DeviceId";
    const std::string BUNDLE_NAME = "BundleName";
    constexpr size_t SIZE = 12;
}

void DistributedRadarTest::SetUpTestCase()
{
    DTEST_LOG << "DistributedRadarTest::SetUpTestCase" << std::endl;
}

void DistributedRadarTest::TearDownTestCase()
{
    DTEST_LOG << "DistributedRadarTest::TearDownTestCase" << std::endl;
}

void DistributedRadarTest::TearDown()
{
    DTEST_LOG << "DistributedRadarTest::TearDown" << std::endl;
}

void DistributedRadarTest::SetUp()
{
    DTEST_LOG << "DistributedRadarTest::SetUp" << std::endl;
}

/**
 * @tc.name: RegisterSoftbusCallbackRes_001
 * @tc.desc: check RegisterSoftbusCallbackRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RegisterSoftbusCallbackRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RegisterSoftbusCallbackRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RegisterSoftbusCallbackRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RegisterSoftbusCallbackRes_001 end" << std::endl;
}

/**
 * @tc.name: RegisterSoftbusCallbackRes_002
 * @tc.desc: check RegisterSoftbusCallbackRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RegisterSoftbusCallbackRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RegisterSoftbusCallbackRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RegisterSoftbusCallbackRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RegisterSoftbusCallbackRes_002 end" << std::endl;
}

/**
 * @tc.name: RegisterFocusedRes_001
 * @tc.desc: check RegisterFocusedRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RegisterFocusedRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RegisterFocusedRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RegisterFocusedRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RegisterFocusedRes_001 end" << std::endl;
}

/**
 * @tc.name: RegisterFocusedRes_002
 * @tc.desc: check RegisterFocusedRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RegisterFocusedRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RegisterFocusedRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RegisterFocusedRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RegisterFocusedRes_002 end" << std::endl;
}

/**
 * @tc.name: DmsFocused_001
 * @tc.desc: check DmsFocused
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, DmsFocused_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest DmsFocused_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().DmsFocused(FUNC, NORMAL);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest DmsFocused_001 end" << std::endl;
}

/**
 * @tc.name: NormalFocusedSendEventRes_001
 * @tc.desc: check NormalFocusedSendEventRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalFocusedSendEventRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalFocusedSendEventRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalFocusedSendEventRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalFocusedSendEventRes_001 end" << std::endl;
}

/**
 * @tc.name: NormalFocusedSendEventRes_002
 * @tc.desc: check NormalFocusedSendEventRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalFocusedSendEventRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalFocusedSendEventRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalFocusedSendEventRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalFocusedSendEventRes_002 end" << std::endl;
}

/**
 * @tc.name: SetFocusedState_001
 * @tc.desc: check SetFocusedState
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SetFocusedState_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SetFocusedState_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SetFocusedState(FUNC);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SetFocusedState_001 end" << std::endl;
}

/**
 * @tc.name: ChangeStateFocusedGetAccessTokenIdRes_001
 * @tc.desc: check ChangeStateFocusedGetAccessTokenIdRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateFocusedGetAccessTokenIdRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedGetAccessTokenIdRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateFocusedGetAccessTokenIdRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedGetAccessTokenIdRes_001 end" << std::endl;
}

/**
 * @tc.name: ChangeStateFocusedGetAccessTokenIdRes_002
 * @tc.desc: check ChangeStateFocusedGetAccessTokenIdRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateFocusedGetAccessTokenIdRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedGetAccessTokenIdRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateFocusedGetAccessTokenIdRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedGetAccessTokenIdRes_002 end" << std::endl;
}

/**
 * @tc.name: ChangeStateFocusedSendEventRes_001
 * @tc.desc: check ChangeStateFocusedSendEventRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateFocusedSendEventRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedSendEventRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateFocusedSendEventRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedSendEventRes_001 end" << std::endl;
}

/**
 * @tc.name: ChangeStateFocusedSendEventRes_002
 * @tc.desc: check ChangeStateFocusedSendEventRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateFocusedSendEventRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedSendEventRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateFocusedSendEventRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedSendEventRes_002 end" << std::endl;
}

/**
 * @tc.name: DmsUnfocused_001
 * @tc.desc: check DmsUnfocused
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, DmsUnfocused_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest DmsUnfocused_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().DmsUnfocused(FUNC);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest DmsUnfocused_001 end" << std::endl;
}

/**
 * @tc.name: NormalUnfocusedGetAccessTokenIdRes_001
 * @tc.desc: check NormalUnfocusedGetAccessTokenIdRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalUnfocusedGetAccessTokenIdRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedGetAccessTokenIdRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalUnfocusedGetAccessTokenIdRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedGetAccessTokenIdRes_001 end" << std::endl;
}

/**
 * @tc.name: NormalUnfocusedGetAccessTokenIdRes_002
 * @tc.desc: check NormalUnfocusedGetAccessTokenIdRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalUnfocusedGetAccessTokenIdRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedGetAccessTokenIdRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalUnfocusedGetAccessTokenIdRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedGetAccessTokenIdRes_002 end" << std::endl;
}

/**
 * @tc.name: NormalUnfocusedSendEventRes_001
 * @tc.desc: check NormalUnfocusedSendEventRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalUnfocusedSendEventRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedSendEventRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalUnfocusedSendEventRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedSendEventRes_001 end" << std::endl;
}

/**
 * @tc.name: NormalUnfocusedSendEventRes_002
 * @tc.desc: check NormalUnfocusedSendEventRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalUnfocusedSendEventRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedSendEventRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalUnfocusedSendEventRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedSendEventRes_002 end" << std::endl;
}

/**
 * @tc.name: RecordTime_001
 * @tc.desc: check RecordTime
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RecordTime_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RecordTime_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RecordTime(FUNC);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RecordTime_001 end" << std::endl;
}

/**
 * @tc.name: MultimodeUnfocusedGetAccessTokenIdRes_001
 * @tc.desc: check MultimodeUnfocusedGetAccessTokenIdRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, MultimodeUnfocusedGetAccessTokenIdRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedGetAccessTokenIdRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().MultimodeUnfocusedGetAccessTokenIdRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedGetAccessTokenIdRes_001 end" << std::endl;
}

/**
 * @tc.name: MultimodeUnfocusedGetAccessTokenIdRes_002
 * @tc.desc: check MultimodeUnfocusedGetAccessTokenIdRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, MultimodeUnfocusedGetAccessTokenIdRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedGetAccessTokenIdRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().MultimodeUnfocusedGetAccessTokenIdRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedGetAccessTokenIdRes_002 end" << std::endl;
}

/**
 * @tc.name: MultimodeUnfocusedSendEventRes_001
 * @tc.desc: check MultimodeUnfocusedSendEventRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, MultimodeUnfocusedSendEventRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedSendEventRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().MultimodeUnfocusedSendEventRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedSendEventRes_001 end" << std::endl;
}

/**
 * @tc.name: MultimodeUnfocusedSendEventRes_002
 * @tc.desc: check MultimodeUnfocusedSendEventRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, MultimodeUnfocusedSendEventRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedSendEventRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().MultimodeUnfocusedSendEventRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedSendEventRes_002 end" << std::endl;
}

/**
 * @tc.name: SetUnfocusedState_001
 * @tc.desc: check SetUnfocusedState
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SetUnfocusedState_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SetUnfocusedState_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SetUnfocusedState(FUNC);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SetUnfocusedState_001 end" << std::endl;
}

/**
 * @tc.name: ChangeStateUnfocusedGetAccessTokenIdRes_001
 * @tc.desc: check ChangeStateUnfocusedGetAccessTokenIdRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateUnfocusedGetAccessTokenIdRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedGetAccessTokenIdRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateUnfocusedGetAccessTokenIdRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedGetAccessTokenIdRes_001 end" << std::endl;
}

/**
 * @tc.name: ChangeStateUnfocusedGetAccessTokenIdRes_002
 * @tc.desc: check ChangeStateUnfocusedGetAccessTokenIdRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateUnfocusedGetAccessTokenIdRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedGetAccessTokenIdRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateUnfocusedGetAccessTokenIdRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedGetAccessTokenIdRes_002 end" << std::endl;
}

/**
 * @tc.name: ChangeStateUnfocusedSendEventRes_001
 * @tc.desc: check ChangeStateUnfocusedSendEventRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateUnfocusedSendEventRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedSendEventRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateUnfocusedSendEventRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedSendEventRes_001 end" << std::endl;
}

/**
 * @tc.name: ChangeStateUnfocusedSendEventRes_002
 * @tc.desc: check ChangeStateUnfocusedSendEventRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateUnfocusedSendEventRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedSendEventRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateUnfocusedSendEventRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedSendEventRes_002 end" << std::endl;
}

/**
 * @tc.name: RecvFocused_001
 * @tc.desc: check RecvFocused
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RecvFocused_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RecvFocused_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RecvFocused(FUNC);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RecvFocused_001 end" << std::endl;
}

/**
 * @tc.name: FocusedGetBundleName_001
 * @tc.desc: check FocusedGetBundleName
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, FocusedGetBundleName_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest FocusedGetBundleName_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().FocusedGetBundleName(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest FocusedGetBundleName_001 end" << std::endl;
}

/**
 * @tc.name: FocusedGetBundleName_002
 * @tc.desc: check FocusedGetBundleName
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, FocusedGetBundleName_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest FocusedGetBundleName_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().FocusedGetBundleName(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest FocusedGetBundleName_002 end" << std::endl;
}

/**
 * @tc.name: NotifyDockFocused_001
 * @tc.desc: check NotifyDockFocused
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NotifyDockFocused_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NotifyDockFocused_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NotifyDockFocused(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NotifyDockFocused_001 end" << std::endl;
}

/**
 * @tc.name: NotifyDockFocused_002
 * @tc.desc: check NotifyDockFocused
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NotifyDockFocused_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NotifyDockFocused_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NotifyDockFocused(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NotifyDockFocused_002 end" << std::endl;
}

/**
 * @tc.name: RecvUnfocused_001
 * @tc.desc: check RecvUnfocused
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RecvUnfocused_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RecvUnfocused_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RecvUnfocused(FUNC);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RecvUnfocused_001 end" << std::endl;
}

/**
 * @tc.name: UnfocusedGetBundleName_001
 * @tc.desc: check UnfocusedGetBundleName
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, UnfocusedGetBundleName_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest UnfocusedGetBundleName_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().UnfocusedGetBundleName(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest UnfocusedGetBundleName_001 end" << std::endl;
}

/**
 * @tc.name: UnfocusedGetBundleName_002
 * @tc.desc: check UnfocusedGetBundleName
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, UnfocusedGetBundleName_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest UnfocusedGetBundleName_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().UnfocusedGetBundleName(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest UnfocusedGetBundleName_002 end" << std::endl;
}

/**
 * @tc.name: NotifyDockUnfocused_001
 * @tc.desc: check NotifyDockUnfocused
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NotifyDockUnfocused_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NotifyDockUnfocused_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NotifyDockUnfocused(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NotifyDockUnfocused_001 end" << std::endl;
}

/**
 * @tc.name: NotifyDockUnfocused_002
 * @tc.desc: check NotifyDockUnfocused
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NotifyDockUnfocused_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NotifyDockUnfocused_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NotifyDockUnfocused(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NotifyDockUnfocused_002 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsContinue_001
 * @tc.desc: check ClickIconDmsContinue
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsContinue_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsContinue_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsContinue(FUNC, ERR_OK, DEVICE_ID, BUNDLE_NAME, BUNDLE_NAME);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsContinue_001 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsContinue_002
 * @tc.desc: check ClickIconDmsContinue
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsContinue_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsContinue_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsContinue(FUNC, ERR_NO, DEVICE_ID, BUNDLE_NAME, BUNDLE_NAME);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsContinue_002 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsStartAbility_001
 * @tc.desc: check ClickIconDmsStartAbility
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsStartAbility_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsStartAbility_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsStartAbility(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsStartAbility_001 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsStartAbility_002
 * @tc.desc: check ClickIconDmsStartAbility
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsStartAbility_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsStartAbility_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsStartAbility(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsStartAbility_002 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsRecvOver_001
 * @tc.desc: check ClickIconDmsRecvOver
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsRecvOver_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsRecvOver(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_001 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsRecvOver_002
 * @tc.desc: check ClickIconDmsRecvOver
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsRecvOver_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsRecvOver(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_002 end" << std::endl;
}

/**
 * @tc.name: SaveDataDmsContinue_001
 * @tc.desc: check SaveDataDmsContinue
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SaveDataDmsContinue_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SaveDataDmsContinue_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SaveDataDmsContinue(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SaveDataDmsContinue_001 end" << std::endl;
}

/**
 * @tc.name: SaveDataDmsContinue_002
 * @tc.desc: check SaveDataDmsContinue
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SaveDataDmsContinue_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SaveDataDmsContinue_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SaveDataDmsContinue(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SaveDataDmsContinue_002 end" << std::endl;
}

/**
 * @tc.name: SaveDataDmsRemoteWant_001
 * @tc.desc: check SaveDataDmsRemoteWant
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SaveDataDmsRemoteWant_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SaveDataDmsRemoteWant_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SaveDataDmsRemoteWant(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SaveDataDmsRemoteWant_001 end" << std::endl;
}

/**
 * @tc.name: SaveDataDmsRemoteWant_002
 * @tc.desc: check SaveDataDmsRemoteWant
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SaveDataDmsRemoteWant_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SaveDataDmsRemoteWant_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SaveDataDmsRemoteWant(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SaveDataDmsRemoteWant_002 end" << std::endl;
}

/**
 * @tc.name: NormalFocusedGetAccessTokenIdRes_001
 * @tc.desc: check NormalFocusedGetAccessTokenIdRes
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalFocusedGetAccessTokenIdRes_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalFocusedGetAccessTokenIdRes_001 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalFocusedGetAccessTokenIdRes(FUNC, ERR_NO);
    EXPECT_EQ(ret, true);

    ret = DmsRadar::GetInstance().NormalFocusedGetAccessTokenIdRes(FUNC, ERR_OK);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalFocusedGetAccessTokenIdRes_001 end" << std::endl;
}

/**
 * @tc.name: GetAnonyUdid_001
 * @tc.desc: check GetAnonyUdid
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, GetAnonyUdid_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest GetAnonyUdid_001 begin" << std::endl;
    std::string udid;
    std::string ret = DmsRadar::GetInstance().GetAnonyUdid(udid);
    EXPECT_EQ(ret, "");

    udid = "***";
    ret = DmsRadar::GetInstance().GetAnonyUdid(udid);
    EXPECT_EQ(ret, "");

    std::string udid1(SIZE, '*');
    ret = DmsRadar::GetInstance().GetAnonyUdid(udid1);
    EXPECT_NE(ret, "");
    DTEST_LOG << "DistributedRadarTest GetAnonyUdid_001 end" << std::endl;
}

/**
 * @tc.name: DmsFocused_002
 * @tc.desc: check DmsFocused with multimode focus mode
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, DmsFocused_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest DmsFocused_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().DmsFocused(FUNC, MULTIMODE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest DmsFocused_002 end" << std::endl;
}

/**
 * @tc.name: DmsFocused_003
 * @tc.desc: check DmsFocused with empty focus mode
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, DmsFocused_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest DmsFocused_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().DmsFocused(FUNC, "");
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest DmsFocused_003 end" << std::endl;
}

/**
 * @tc.name: RegisterSoftbusCallbackRes_003
 * @tc.desc: check RegisterSoftbusCallbackRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RegisterSoftbusCallbackRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RegisterSoftbusCallbackRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RegisterSoftbusCallbackRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().RegisterSoftbusCallbackRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RegisterSoftbusCallbackRes_003 end" << std::endl;
}

/**
 * @tc.name: RegisterFocusedRes_003
 * @tc.desc: check RegisterFocusedRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RegisterFocusedRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RegisterFocusedRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RegisterFocusedRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().RegisterFocusedRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RegisterFocusedRes_003 end" << std::endl;
}

/**
 * @tc.name: NormalFocusedGetAccessTokenIdRes_002
 * @tc.desc: check NormalFocusedGetAccessTokenIdRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalFocusedGetAccessTokenIdRes_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalFocusedGetAccessTokenIdRes_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalFocusedGetAccessTokenIdRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().NormalFocusedGetAccessTokenIdRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalFocusedGetAccessTokenIdRes_002 end" << std::endl;
}

/**
 * @tc.name: NormalFocusedSendEventRes_003
 * @tc.desc: check NormalFocusedSendEventRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalFocusedSendEventRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalFocusedSendEventRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalFocusedSendEventRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().NormalFocusedSendEventRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalFocusedSendEventRes_003 end" << std::endl;
}

/**
 * @tc.name: SetFocusedState_002
 * @tc.desc: check SetFocusedState with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SetFocusedState_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SetFocusedState_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SetFocusedState("");
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SetFocusedState_002 end" << std::endl;
}

/**
 * @tc.name: ChangeStateFocusedGetAccessTokenIdRes_003
 * @tc.desc: check ChangeStateFocusedGetAccessTokenIdRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateFocusedGetAccessTokenIdRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedGetAccessTokenIdRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateFocusedGetAccessTokenIdRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().ChangeStateFocusedGetAccessTokenIdRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedGetAccessTokenIdRes_003 end" << std::endl;
}

/**
 * @tc.name: ChangeStateFocusedSendEventRes_003
 * @tc.desc: check ChangeStateFocusedSendEventRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateFocusedSendEventRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedSendEventRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateFocusedSendEventRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().ChangeStateFocusedSendEventRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedSendEventRes_003 end" << std::endl;
}

/**
 * @tc.name: DmsUnfocused_002
 * @tc.desc: check DmsUnfocused with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, DmsUnfocused_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest DmsUnfocused_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().DmsUnfocused("");
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest DmsUnfocused_002 end" << std::endl;
}

/**
 * @tc.name: NormalUnfocusedGetAccessTokenIdRes_003
 * @tc.desc: check NormalUnfocusedGetAccessTokenIdRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalUnfocusedGetAccessTokenIdRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedGetAccessTokenIdRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalUnfocusedGetAccessTokenIdRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().NormalUnfocusedGetAccessTokenIdRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedGetAccessTokenIdRes_003 end" << std::endl;
}

/**
 * @tc.name: NormalUnfocusedSendEventRes_003
 * @tc.desc: check NormalUnfocusedSendEventRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalUnfocusedSendEventRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedSendEventRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalUnfocusedSendEventRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().NormalUnfocusedSendEventRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedSendEventRes_003 end" << std::endl;
}

/**
 * @tc.name: RecordTime_002
 * @tc.desc: check RecordTime with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RecordTime_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RecordTime_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RecordTime("");
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RecordTime_002 end" << std::endl;
}

/**
 * @tc.name: MultimodeUnfocusedGetAccessTokenIdRes_003
 * @tc.desc: check MultimodeUnfocusedGetAccessTokenIdRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, MultimodeUnfocusedGetAccessTokenIdRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedGetAccessTokenIdRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().MultimodeUnfocusedGetAccessTokenIdRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().MultimodeUnfocusedGetAccessTokenIdRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedGetAccessTokenIdRes_003 end" << std::endl;
}

/**
 * @tc.name: MultimodeUnfocusedSendEventRes_003
 * @tc.desc: check MultimodeUnfocusedSendEventRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, MultimodeUnfocusedSendEventRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedSendEventRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().MultimodeUnfocusedSendEventRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().MultimodeUnfocusedSendEventRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedSendEventRes_003 end" << std::endl;
}

/**
 * @tc.name: SetUnfocusedState_002
 * @tc.desc: check SetUnfocusedState with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SetUnfocusedState_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SetUnfocusedState_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SetUnfocusedState("");
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SetUnfocusedState_002 end" << std::endl;
}

/**
 * @tc.name: ChangeStateUnfocusedGetAccessTokenIdRes_003
 * @tc.desc: check ChangeStateUnfocusedGetAccessTokenIdRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateUnfocusedGetAccessTokenIdRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedGetAccessTokenIdRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateUnfocusedGetAccessTokenIdRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().ChangeStateUnfocusedGetAccessTokenIdRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedGetAccessTokenIdRes_003 end" << std::endl;
}

/**
 * @tc.name: ChangeStateUnfocusedSendEventRes_003
 * @tc.desc: check ChangeStateUnfocusedSendEventRes with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateUnfocusedSendEventRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedSendEventRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateUnfocusedSendEventRes("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().ChangeStateUnfocusedSendEventRes("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedSendEventRes_003 end" << std::endl;
}

/**
 * @tc.name: RecvFocused_002
 * @tc.desc: check RecvFocused with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RecvFocused_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RecvFocused_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RecvFocused("");
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RecvFocused_002 end" << std::endl;
}

/**
 * @tc.name: FocusedGetBundleName_003
 * @tc.desc: check FocusedGetBundleName with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, FocusedGetBundleName_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest FocusedGetBundleName_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().FocusedGetBundleName("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().FocusedGetBundleName("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest FocusedGetBundleName_003 end" << std::endl;
}

/**
 * @tc.name: NotifyDockFocused_003
 * @tc.desc: check NotifyDockFocused with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NotifyDockFocused_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NotifyDockFocused_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NotifyDockFocused("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().NotifyDockFocused("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NotifyDockFocused_003 end" << std::endl;
}

/**
 * @tc.name: RecvUnfocused_002
 * @tc.desc: check RecvUnfocused with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RecvUnfocused_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RecvUnfocused_002 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RecvUnfocused("");
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RecvUnfocused_002 end" << std::endl;
}

/**
 * @tc.name: UnfocusedGetBundleName_003
 * @tc.desc: check UnfocusedGetBundleName with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, UnfocusedGetBundleName_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest UnfocusedGetBundleName_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().UnfocusedGetBundleName("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().UnfocusedGetBundleName("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest UnfocusedGetBundleName_003 end" << std::endl;
}

/**
 * @tc.name: NotifyDockUnfocused_003
 * @tc.desc: check NotifyDockUnfocused with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NotifyDockUnfocused_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NotifyDockUnfocused_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NotifyDockUnfocused("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().NotifyDockUnfocused("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NotifyDockUnfocused_003 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsContinue_003
 * @tc.desc: check ClickIconDmsContinue with empty device id
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsContinue_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsContinue_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsContinue(FUNC, ERR_OK, "", BUNDLE_NAME, BUNDLE_NAME);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsContinue_003 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsContinue_004
 * @tc.desc: check ClickIconDmsContinue with empty bundle names
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsContinue_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsContinue_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsContinue(FUNC, ERR_OK, DEVICE_ID, "", "");
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().ClickIconDmsContinue(FUNC, ERR_NO, DEVICE_ID, "", "");
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsContinue_004 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsStartAbility_003
 * @tc.desc: check ClickIconDmsStartAbility with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsStartAbility_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsStartAbility_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsStartAbility("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().ClickIconDmsStartAbility("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsStartAbility_003 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsRecvOver_003
 * @tc.desc: check ClickIconDmsRecvOver with MISSION_NOT_FOCUSED error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsRecvOver_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsRecvOver(FUNC, MISSION_NOT_FOCUSED);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_003 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsRecvOver_004
 * @tc.desc: check ClickIconDmsRecvOver with MISSION_NOT_CONTINUE_ACTIVE error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsRecvOver_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsRecvOver(FUNC, MISSION_NOT_CONTINUE_ACTIVE);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_004 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsRecvOver_005
 * @tc.desc: check ClickIconDmsRecvOver with CONTINUE_ON_CONTINUE_FAILED error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsRecvOver_005, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_005 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsRecvOver(FUNC, CONTINUE_ON_CONTINUE_FAILED);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_005 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsRecvOver_006
 * @tc.desc: check ClickIconDmsRecvOver with CONTINUE_REMOTE_VERSION_MISMATCH error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsRecvOver_006, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_006 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsRecvOver(FUNC, CONTINUE_REMOTE_VERSION_MISMATCH);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_006 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsRecvOver_007
 * @tc.desc: check ClickIconDmsRecvOver with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsRecvOver_007, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_007 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsRecvOver("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().ClickIconDmsRecvOver("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsRecvOver_007 end" << std::endl;
}

/**
 * @tc.name: SaveDataDmsContinue_003
 * @tc.desc: check SaveDataDmsContinue with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SaveDataDmsContinue_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SaveDataDmsContinue_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SaveDataDmsContinue("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().SaveDataDmsContinue("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SaveDataDmsContinue_003 end" << std::endl;
}

/**
 * @tc.name: SaveDataDmsRemoteWant_003
 * @tc.desc: check SaveDataDmsRemoteWant with empty func
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SaveDataDmsRemoteWant_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SaveDataDmsRemoteWant_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SaveDataDmsRemoteWant("", ERR_OK);
    EXPECT_EQ(ret, true);
    ret = DmsRadar::GetInstance().SaveDataDmsRemoteWant("", ERR_NO);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SaveDataDmsRemoteWant_003 end" << std::endl;
}

/**
 * @tc.name: GetAnonyUdid_002
 * @tc.desc: check GetAnonyUdid with exactly minimum length string
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, GetAnonyUdid_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest GetAnonyUdid_002 begin" << std::endl;
    std::string udid(SIZE, 'a');
    std::string ret = DmsRadar::GetInstance().GetAnonyUdid(udid);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("**"), std::string::npos);
    DTEST_LOG << "DistributedRadarTest GetAnonyUdid_002 end" << std::endl;
}

/**
 * @tc.name: GetAnonyUdid_003
 * @tc.desc: check GetAnonyUdid with long string
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, GetAnonyUdid_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest GetAnonyUdid_003 begin" << std::endl;
    std::string udid = "abcdefghijklmnopqrstuvwxyz1234567890ABCDEF";
    std::string ret = DmsRadar::GetInstance().GetAnonyUdid(udid);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret, udid);
    DTEST_LOG << "DistributedRadarTest GetAnonyUdid_003 end" << std::endl;
}

/**
 * @tc.name: GetAnonyUdid_004
 * @tc.desc: check GetAnonyUdid with string shorter than minimum length
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, GetAnonyUdid_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest GetAnonyUdid_004 begin" << std::endl;
    std::string udid = "123456789";
    std::string ret = DmsRadar::GetInstance().GetAnonyUdid(udid);
    EXPECT_EQ(ret, "");
    udid = "a";
    ret = DmsRadar::GetInstance().GetAnonyUdid(udid);
    EXPECT_EQ(ret, "");
    DTEST_LOG << "DistributedRadarTest GetAnonyUdid_004 end" << std::endl;
}

/**
 * @tc.name: RegisterSoftbusCallbackRes_004
 * @tc.desc: check RegisterSoftbusCallbackRes with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RegisterSoftbusCallbackRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RegisterSoftbusCallbackRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RegisterSoftbusCallbackRes(FUNC, 999999);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RegisterSoftbusCallbackRes_004 end" << std::endl;
}

/**
 * @tc.name: RegisterFocusedRes_004
 * @tc.desc: check RegisterFocusedRes with negative error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, RegisterFocusedRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest RegisterFocusedRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().RegisterFocusedRes(FUNC, -1);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest RegisterFocusedRes_004 end" << std::endl;
}

/**
 * @tc.name: NormalFocusedGetAccessTokenIdRes_003
 * @tc.desc: check NormalFocusedGetAccessTokenIdRes with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalFocusedGetAccessTokenIdRes_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalFocusedGetAccessTokenIdRes_003 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalFocusedGetAccessTokenIdRes(FUNC, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalFocusedGetAccessTokenIdRes_003 end" << std::endl;
}

/**
 * @tc.name: NormalFocusedSendEventRes_004
 * @tc.desc: check NormalFocusedSendEventRes with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalFocusedSendEventRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalFocusedSendEventRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalFocusedSendEventRes(FUNC, 29360199);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalFocusedSendEventRes_004 end" << std::endl;
}

/**
 * @tc.name: ChangeStateFocusedGetAccessTokenIdRes_004
 * @tc.desc: check ChangeStateFocusedGetAccessTokenIdRes with negative error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateFocusedGetAccessTokenIdRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedGetAccessTokenIdRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateFocusedGetAccessTokenIdRes(FUNC, -100);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedGetAccessTokenIdRes_004 end" << std::endl;
}

/**
 * @tc.name: ChangeStateFocusedSendEventRes_004
 * @tc.desc: check ChangeStateFocusedSendEventRes with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateFocusedSendEventRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedSendEventRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateFocusedSendEventRes(FUNC, 29360204);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateFocusedSendEventRes_004 end" << std::endl;
}

/**
 * @tc.name: NormalUnfocusedGetAccessTokenIdRes_004
 * @tc.desc: check NormalUnfocusedGetAccessTokenIdRes with negative error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalUnfocusedGetAccessTokenIdRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedGetAccessTokenIdRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalUnfocusedGetAccessTokenIdRes(FUNC, -1);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedGetAccessTokenIdRes_004 end" << std::endl;
}

/**
 * @tc.name: NormalUnfocusedSendEventRes_004
 * @tc.desc: check NormalUnfocusedSendEventRes with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NormalUnfocusedSendEventRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedSendEventRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NormalUnfocusedSendEventRes(FUNC, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NormalUnfocusedSendEventRes_004 end" << std::endl;
}

/**
 * @tc.name: MultimodeUnfocusedGetAccessTokenIdRes_004
 * @tc.desc: check MultimodeUnfocusedGetAccessTokenIdRes with negative error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, MultimodeUnfocusedGetAccessTokenIdRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedGetAccessTokenIdRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().MultimodeUnfocusedGetAccessTokenIdRes(FUNC, -1);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedGetAccessTokenIdRes_004 end" << std::endl;
}

/**
 * @tc.name: MultimodeUnfocusedSendEventRes_004
 * @tc.desc: check MultimodeUnfocusedSendEventRes with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, MultimodeUnfocusedSendEventRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedSendEventRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().MultimodeUnfocusedSendEventRes(FUNC, 29360233);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest MultimodeUnfocusedSendEventRes_004 end" << std::endl;
}

/**
 * @tc.name: ChangeStateUnfocusedGetAccessTokenIdRes_004
 * @tc.desc: check ChangeStateUnfocusedGetAccessTokenIdRes with negative error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateUnfocusedGetAccessTokenIdRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedGetAccessTokenIdRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateUnfocusedGetAccessTokenIdRes(FUNC, -1);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedGetAccessTokenIdRes_004 end" << std::endl;
}

/**
 * @tc.name: ChangeStateUnfocusedSendEventRes_004
 * @tc.desc: check ChangeStateUnfocusedSendEventRes with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ChangeStateUnfocusedSendEventRes_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedSendEventRes_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ChangeStateUnfocusedSendEventRes(FUNC, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ChangeStateUnfocusedSendEventRes_004 end" << std::endl;
}

/**
 * @tc.name: FocusedGetBundleName_004
 * @tc.desc: check FocusedGetBundleName with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, FocusedGetBundleName_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest FocusedGetBundleName_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().FocusedGetBundleName(FUNC, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest FocusedGetBundleName_004 end" << std::endl;
}

/**
 * @tc.name: NotifyDockFocused_004
 * @tc.desc: check NotifyDockFocused with negative error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NotifyDockFocused_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NotifyDockFocused_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NotifyDockFocused(FUNC, -1);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NotifyDockFocused_004 end" << std::endl;
}

/**
 * @tc.name: UnfocusedGetBundleName_004
 * @tc.desc: check UnfocusedGetBundleName with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, UnfocusedGetBundleName_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest UnfocusedGetBundleName_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().UnfocusedGetBundleName(FUNC, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest UnfocusedGetBundleName_004 end" << std::endl;
}

/**
 * @tc.name: NotifyDockUnfocused_004
 * @tc.desc: check NotifyDockUnfocused with negative error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, NotifyDockUnfocused_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest NotifyDockUnfocused_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().NotifyDockUnfocused(FUNC, -1);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest NotifyDockUnfocused_004 end" << std::endl;
}

/**
 * @tc.name: ClickIconDmsStartAbility_004
 * @tc.desc: check ClickIconDmsStartAbility with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, ClickIconDmsStartAbility_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest ClickIconDmsStartAbility_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().ClickIconDmsStartAbility(FUNC, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest ClickIconDmsStartAbility_004 end" << std::endl;
}

/**
 * @tc.name: SaveDataDmsContinue_004
 * @tc.desc: check SaveDataDmsContinue with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SaveDataDmsContinue_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SaveDataDmsContinue_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SaveDataDmsContinue(FUNC, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SaveDataDmsContinue_004 end" << std::endl;
}

/**
 * @tc.name: SaveDataDmsRemoteWant_004
 * @tc.desc: check SaveDataDmsRemoteWant with large error code
 * @tc.type: FUNC
 */
HWTEST_F(DistributedRadarTest, SaveDataDmsRemoteWant_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedRadarTest SaveDataDmsRemoteWant_004 begin" << std::endl;
    bool ret = DmsRadar::GetInstance().SaveDataDmsRemoteWant(FUNC, 29360234);
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DistributedRadarTest SaveDataDmsRemoteWant_004 end" << std::endl;
}
}
}