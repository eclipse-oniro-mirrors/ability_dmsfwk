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

#include "dms_continue_time_dumper_test.h"

#include <chrono>

#include "datetime_ex.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {

namespace {
    const std::string BUNDLE_NAME = "com.ohos.permissionmanager";
    const std::string ABILITY_NAME = "com.ohos.permissionmanager.MainAbility";
    const std::string NETWORK_ID = "NetworkId";
    constexpr int32_t DMSDURATION_TOTALTIME = 2;
}

void DmsDurationTest::SetUpTestCase()
{
    DTEST_LOG << "DmsDurationTest::SetUpTestCase" << std::endl;
}

void DmsDurationTest::TearDownTestCase()
{
    DTEST_LOG << "DmsDurationTest::TearDownTestCase" << std::endl;
}

void DmsDurationTest::TearDown()
{
    DTEST_LOG << "DmsDurationTest::TearDown" << std::endl;
}

void DmsDurationTest::SetUp()
{
    DTEST_LOG << "DmsDurationTest::SetUp" << std::endl;
}

void DmsContinueTimeTest::SetUpTestCase()
{
    DTEST_LOG << "DmsContinueTimeTest::SetUpTestCase" << std::endl;
}

void DmsContinueTimeTest::TearDownTestCase()
{
    DTEST_LOG << "DmsContinueTimeTest::TearDownTestCase" << std::endl;
}

void DmsContinueTimeTest::TearDown()
{
    DTEST_LOG << "DmsContinueTimeTest::TearDown" << std::endl;
}

void DmsContinueTimeTest::SetUp()
{
    DTEST_LOG << "DmsContinueTimeTest::SetUp" << std::endl;
    DmsContinueTime::GetInstance().Init();
}

/**
 * @tc.name: SetBeginTime_001
 * @tc.desc: test SetBeginTime func
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, SetBeginTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest SetBeginTime_001 begin" << std::endl;
    int64_t time = GetTickCount();
    dmsDuration.SetBeginTime(time);
    int64_t ret = dmsDuration.GetBeginTime();
    EXPECT_EQ(ret, time);
    DTEST_LOG << "DmsDurationTest SetBeginTime_001 end" << std::endl;
}

/**
 * @tc.name: SetEndTime_001
 * @tc.desc: test SetEndTime func
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, SetEndTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest SetEndTime_001 begin" << std::endl;
    int64_t time = GetTickCount();
    dmsDuration.SetEndTime(time);
    int64_t ret = dmsDuration.GetEndTime();
    EXPECT_EQ(ret, time);
    DTEST_LOG << "DmsDurationTest SetEndTime_001 end" << std::endl;
}

/**
 * @tc.name: SetDurationTime_001
 * @tc.desc: test SetDurationTime func
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, SetDurationTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest SetDurationTime_001 begin" << std::endl;
    int64_t time = GetTickCount();
    dmsDuration.SetDurationTime(time);
    int64_t ret = dmsDuration.GetDurationTime();
    EXPECT_EQ(ret, time);
    DTEST_LOG << "DmsDurationTest SetDurationTime_001 end" << std::endl;
}

/**
 * @tc.name: SetStrTime_001
 * @tc.desc: test SetStrTime func
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, SetStrTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest SetStrTime_001 begin" << std::endl;
    dmsDuration.SetStrTime(BUNDLE_NAME);
    std::string info = dmsDuration.GetStrTime();
    EXPECT_EQ(info.empty(), false);
    DTEST_LOG << "DmsDurationTest SetStrTime_001 end" << std::endl;
}

/**
 * @tc.name: SetDurationName_001
 * @tc.desc: test SetDurationName func
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, SetDurationName_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest SetDurationName_001 begin" << std::endl;
    dmsDuration.SetDurationName(BUNDLE_NAME);
    std::string info = dmsDuration.GetDurationName();
    EXPECT_EQ(info.empty(), false);
    DTEST_LOG << "DmsDurationTest SetDurationName_001 end" << std::endl;
}

/**
 * @tc.name: Init_001
 * @tc.desc: test Init func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, Init_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest Init_001 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    bool ret = DmsContinueTime::GetInstance().GetDstInfo().bundleName.empty();
    EXPECT_EQ(ret, true);
    DTEST_LOG << "DmsContinueTimeTest Init_001 end" << std::endl;
}

/**
 * @tc.name: SetPull_001
 * @tc.desc: test SetPull func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, SetPull_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest SetPull_001 begin" << std::endl;
    DmsContinueTime::GetInstance().SetPull(false);
    bool ret = DmsContinueTime::GetInstance().GetPull();
    EXPECT_EQ(ret, false);
    DTEST_LOG << "DmsContinueTimeTest SetPull_001 end" << std::endl;
}

/**
 * @tc.name: SetSrcBundleName_001
 * @tc.desc: test SetSrcBundleName func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, SetSrcBundleName_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest SetSrcBundleName_001 begin" << std::endl;
    DmsContinueTime::GetInstance().SetSrcBundleName(BUNDLE_NAME);
    DmsContinueTime::GetInstance().SetSrcAbilityName(ABILITY_NAME);
    DmsContinueTime::GetInstance().SetDstBundleName(BUNDLE_NAME);
    DmsContinueTime::GetInstance().SetDstAbilityName(ABILITY_NAME);
    DmsContinueTime::GetInstance().SetNetWorkId(NETWORK_ID, NETWORK_ID);
    bool ret = DmsContinueTime::GetInstance().GetDstInfo().bundleName.empty();
    EXPECT_EQ(ret, false);
    DTEST_LOG << "DmsContinueTimeTest SetSrcBundleName_001 end" << std::endl;
}

/**
 * @tc.name: SetSaveDataDurationBegin_001
 * @tc.desc: test SetSaveDataDurationBegin func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, SetSaveDataDurationBegin_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest SetSaveDataDurationBegin_001 begin" << std::endl;
    DmsContinueTime::GetInstance().SetDeviceNamePush();
    DmsContinueTime::GetInstance().SetDeviceNamePull();

    int64_t begin = GetTickCount();
    DmsContinueTime::GetInstance().SetDurationBegin(DMSDURATION_TOTALTIME, begin);
    DmsContinueTime::GetInstance().SetDurationEnd(DMSDURATION_TOTALTIME, begin);
    DmsContinueTime::GetInstance().SetDurationStrTime(DMSDURATION_TOTALTIME, BUNDLE_NAME);
    DmsContinueTime::GetInstance().SetSaveDataDurationBegin(begin);
    int64_t ret = DmsContinueTime::GetInstance().GetSaveDataDuration().GetBeginTime();
    EXPECT_NE(ret, 0);
    DTEST_LOG << "DmsContinueTimeTest SetSaveDataDurationBegin_001 end" << std::endl;
}

/**
 * @tc.name: SetSaveDataDurationEnd_001
 * @tc.desc: test SetSaveDataDurationEnd func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, SetSaveDataDurationEnd_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest SetSaveDataDurationEnd_001 begin" << std::endl;
    int64_t end = GetTickCount();
    DmsContinueTime::GetInstance().SetSaveDataDurationEnd(end);
    int64_t ret = DmsContinueTime::GetInstance().GetSaveDataDuration().GetEndTime();
    EXPECT_NE(ret, 0);
    DTEST_LOG << "DmsContinueTimeTest SetSaveDataDurationEnd_001 end" << std::endl;
}

/**
 * @tc.name: WriteDurationInfo_001
 * @tc.desc: test WriteDurationInfo func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, WriteDurationInfo_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest WriteDurationInfo_001 begin" << std::endl;
    int64_t begin = GetTickCount();
    DmsContinueTime::GetInstance().SetSaveDataDurationBegin(begin);
    int64_t end = GetTickCount();
    DmsContinueTime::GetInstance().SetSaveDataDurationEnd(end);
    std::string info = DmsContinueTime::GetInstance().WriteDurationInfo(
        DmsContinueTime::GetInstance().GetSaveDataDuration());
    EXPECT_EQ(info.empty(), false);
    DTEST_LOG << "DmsContinueTimeTest WriteDurationInfo_001 end" << std::endl;
}

/**
 * @tc.name: ReadDurationInfo_001
 * @tc.desc: test ReadDurationInfo func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, ReadDurationInfo_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest ReadDurationInfo_001 begin" << std::endl;
    int64_t begin = GetTickCount();
    DmsContinueTime::GetInstance().SetSaveDataDurationBegin(begin);
    int64_t end = GetTickCount();
    DmsContinueTime::GetInstance().SetSaveDataDurationEnd(end);
    std::string info = DmsContinueTime::GetInstance().WriteDurationInfo(
        DmsContinueTime::GetInstance().GetSaveDataDuration());
    DmsContinueTime::GetInstance().ReadDurationInfo(info.c_str());
    int64_t ret = DmsContinueTime::GetInstance().GetSaveDataDuration().GetBeginTime();
    EXPECT_NE(ret, 0);
    DTEST_LOG << "DmsContinueTimeTest ReadDurationInfo_001 end" << std::endl;
}

/**
 * @tc.name: WriteDstInfo_001
 * @tc.desc: test WriteDstInfo func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, WriteDstInfo_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest WriteDstInfo_001 begin" << std::endl;
    std::string info = DmsContinueTime::GetInstance().WriteDstInfo(BUNDLE_NAME, ABILITY_NAME);
    EXPECT_EQ(info.empty(), false);
    DTEST_LOG << "DmsContinueTimeTest WriteDstInfo_001 end" << std::endl;
}

/**
 * @tc.name: ReadDstInfo_001
 * @tc.desc: test ReadDstInfo func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, ReadDstInfo_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest ReadDstInfo_001 begin" << std::endl;
    std::string info = DmsContinueTime::GetInstance().WriteDstInfo(BUNDLE_NAME, ABILITY_NAME);
    DmsContinueTime::GetInstance().ReadDstInfo(info.c_str());
    bool ret = DmsContinueTime::GetInstance().GetDstInfo().bundleName.empty();
    EXPECT_EQ(ret, false);
    DTEST_LOG << "DmsContinueTimeTest ReadDstInfo_001 end" << std::endl;
}

/**
 * @tc.name: GetCurrentTime_001
 * @tc.desc: test GetCurrentTime func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetCurrentTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetCurrentTime_001 begin" << std::endl;
    std::string strTime = DmsContinueTime::GetInstance().GetCurrentTime();
    EXPECT_EQ(strTime.empty(), false);
    DTEST_LOG << "DmsContinueTimeTest GetCurrentTime_001 end" << std::endl;
}

/**
 * @tc.name: DealDurationPull_001
 * @tc.desc: test DealDurationPull func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, DealDurationPull_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest DealDurationPull_001 begin" << std::endl;
    int64_t begin = GetTickCount();
    DmsContinueTime::GetInstance().SetSaveDataDurationBegin(begin);
    int64_t end = GetTickCount();
    DmsContinueTime::GetInstance().SetSaveDataDurationEnd(end);
    DmsContinueTime::GetInstance().DealDurationPull();
    int64_t ret = DmsContinueTime::GetInstance().GetSaveDataDuration().GetBeginTime();
    EXPECT_NE(ret, 0);
    DTEST_LOG << "DmsContinueTimeTest DealDurationPull_001 end" << std::endl;
}

/**
 * @tc.name: DealDurationPush_001
 * @tc.desc: test DealDurationPush func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, DealDurationPush_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest DealDurationPush_001 begin" << std::endl;
    int64_t begin = GetTickCount();
    DmsContinueTime::GetInstance().SetSaveDataDurationBegin(begin);
    int64_t end = GetTickCount();
    DmsContinueTime::GetInstance().SetSaveDataDurationEnd(end);
    DmsContinueTime::GetInstance().DealDurationPush();
    int64_t ret = DmsContinueTime::GetInstance().GetSaveDataDuration().GetBeginTime();
    EXPECT_NE(ret, 0);
    DTEST_LOG << "DmsContinueTimeTest DealDurationPush_001 end" << std::endl;
}

/**
 * @tc.name: AppendInfo_001
 * @tc.desc: test AppendInfo func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, AppendInfo_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest AppendInfo_001 begin" << std::endl;
    std::string result;
    DmsContinueTime::GetInstance().SetSrcBundleName(BUNDLE_NAME);
    DmsContinueTime::GetInstance().SetDstBundleName(BUNDLE_NAME);
    DmsContinueTime::GetInstance().SetPull(true);
    DmsContinueTime::GetInstance().AppendInfo();
    DmsContinueTime::GetInstance().ShowInfo(result);
    EXPECT_EQ(result.empty(), false);
    DTEST_LOG << "DmsContinueTimeTest AppendInfo_001 end" << std::endl;
}

/**
 * @tc.name: AppendInfo_002
 * @tc.desc: test AppendInfo func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, AppendInfo_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest AppendInfo_002 begin" << std::endl;
    std::string result;
    DmsContinueTime::GetInstance().SetSrcBundleName(BUNDLE_NAME);
    DmsContinueTime::GetInstance().SetDstBundleName(BUNDLE_NAME);
    DmsContinueTime::GetInstance().SetPull(false);
    DmsContinueTime::GetInstance().AppendInfo();
    DmsContinueTime::GetInstance().ShowInfo(result);
    EXPECT_EQ(result.empty(), false);
    DTEST_LOG << "DmsContinueTimeTest AppendInfo_002 end" << std::endl;
}

/**
 * @tc.name: ShowInfo_001
 * @tc.desc: test ShowInfo func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, ShowInfo_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest ShowInfo_001 begin" << std::endl;
    std::string result;
    DmsContinueTime::GetInstance().ShowInfo(result);
    EXPECT_EQ(result.empty(), false);
    DTEST_LOG << "DmsContinueTimeTest ShowInfo_001 end" << std::endl;
}

/**
 * @tc.name: GetStartAbilityTimePair_001
 * @tc.desc: test GetStartAbilityTimePair func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetStartAbilityTimePair_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetStartAbilityTimePair_001 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    auto ret = DmsContinueTime::GetInstance().GetStartAbilityTimePair();
    EXPECT_EQ(ret.first, "");
    EXPECT_EQ(ret.second, 0);

    DmsContinueTime::GetInstance().SetStartAbilityTime(BUNDLE_NAME, 1000);
    ret = DmsContinueTime::GetInstance().GetStartAbilityTimePair();
    EXPECT_EQ(ret.first, BUNDLE_NAME);
    EXPECT_EQ(ret.second, 1000);
    DTEST_LOG << "DmsContinueTimeTest GetStartAbilityTimePair_001 end" << std::endl;
}

/**
 * @tc.name: GetAppLaunchTime_001
 * @tc.desc: test GetAppLaunchTime func when bundleName does not match
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetAppLaunchTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetAppLaunchTime_001 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    DmsContinueTime::GetInstance().SetStartAbilityTime(BUNDLE_NAME, 1000);
    int64_t ret = DmsContinueTime::GetInstance().GetAppLaunchTime("wrongBundleName");
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsContinueTimeTest GetAppLaunchTime_001 end" << std::endl;
}

/**
 * @tc.name: GetAppLaunchTime_002
 * @tc.desc: test GetAppLaunchTime func when bundleName matches
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetAppLaunchTime_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetAppLaunchTime_002 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    auto now = std::chrono::system_clock::now();
    auto nowMs = std::chrono::time_point_cast<std::chrono::milliseconds>(now);
    int64_t beginTime = nowMs.time_since_epoch().count();
    DmsContinueTime::GetInstance().SetStartAbilityTime(BUNDLE_NAME, beginTime);
    int64_t ret = DmsContinueTime::GetInstance().GetAppLaunchTime(BUNDLE_NAME);
    EXPECT_GE(ret, 0);
    DTEST_LOG << "DmsContinueTimeTest GetAppLaunchTime_002 end" << std::endl;
}

/**
 * @tc.name: GetSourceNetworkId_001
 * @tc.desc: test GetSourceNetworkId func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetSourceNetworkId_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetSourceNetworkId_001 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    std::string ret = DmsContinueTime::GetInstance().GetSourceNetworkId();
    EXPECT_EQ(ret, "");

    DmsContinueTime::GetInstance().SetNetWorkId(NETWORK_ID, "");
    ret = DmsContinueTime::GetInstance().GetSourceNetworkId();
    EXPECT_EQ(ret, NETWORK_ID);
    DTEST_LOG << "DmsContinueTimeTest GetSourceNetworkId_001 end" << std::endl;
}

/**
 * @tc.name: GetSinkNetworkId_001
 * @tc.desc: test GetSinkNetworkId func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetSinkNetworkId_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetSinkNetworkId_001 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    std::string ret = DmsContinueTime::GetInstance().GetSinkNetworkId();
    EXPECT_EQ(ret, "");

    DmsContinueTime::GetInstance().SetNetWorkId("", NETWORK_ID);
    ret = DmsContinueTime::GetInstance().GetSinkNetworkId();
    EXPECT_EQ(ret, NETWORK_ID);
    DTEST_LOG << "DmsContinueTimeTest GetSinkNetworkId_001 end" << std::endl;
}

/**
 * @tc.name: GetStartAbilityTime_001
 * @tc.desc: test GetStartAbilityTime func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetStartAbilityTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetStartAbilityTime_001 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    int64_t ret = DmsContinueTime::GetInstance().GetStartAbilityTime();
    EXPECT_EQ(ret, 0);

    DmsContinueTime::GetInstance().SetStartAbilityTime(BUNDLE_NAME, 1000);
    ret = DmsContinueTime::GetInstance().GetStartAbilityTime();
    EXPECT_EQ(ret, 1000);
    DTEST_LOG << "DmsContinueTimeTest GetStartAbilityTime_001 end" << std::endl;
}

/**
 * @tc.name: Constructor_001
 * @tc.desc: test DmsDuration constructor with params
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, Constructor_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest Constructor_001 begin" << std::endl;
    int64_t begin = 1000;
    int64_t end = 2000;
    std::string name = "testDuration";
    DmsDuration duration(begin, end, name);
    EXPECT_EQ(duration.GetBeginTime(), begin);
    EXPECT_EQ(duration.GetEndTime(), end);
    EXPECT_EQ(duration.GetDurationName(), name);
    DTEST_LOG << "DmsDurationTest Constructor_001 end" << std::endl;
}

/**
 * @tc.name: GetBeginTime_001
 * @tc.desc: test GetBeginTime default value
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, GetBeginTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest GetBeginTime_001 begin" << std::endl;
    DmsDuration duration;
    int64_t ret = duration.GetBeginTime();
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsDurationTest GetBeginTime_001 end" << std::endl;
}

/**
 * @tc.name: GetEndTime_001
 * @tc.desc: test GetEndTime default value
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, GetEndTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest GetEndTime_001 begin" << std::endl;
    DmsDuration duration;
    int64_t ret = duration.GetEndTime();
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsDurationTest GetEndTime_001 end" << std::endl;
}

/**
 * @tc.name: GetDurationTime_001
 * @tc.desc: test GetDurationTime default value
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, GetDurationTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest GetDurationTime_001 begin" << std::endl;
    DmsDuration duration;
    int64_t ret = duration.GetDurationTime();
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsDurationTest GetDurationTime_001 end" << std::endl;
}

/**
 * @tc.name: GetStrTime_001
 * @tc.desc: test GetStrTime default and after set
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, GetStrTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest GetStrTime_001 begin" << std::endl;
    DmsDuration duration;
    std::string ret = duration.GetStrTime();
    EXPECT_EQ(ret, "");
    duration.SetStrTime("testStr");
    ret = duration.GetStrTime();
    EXPECT_EQ(ret, "testStr");
    DTEST_LOG << "DmsDurationTest GetStrTime_001 end" << std::endl;
}

/**
 * @tc.name: GetDurationName_001
 * @tc.desc: test GetDurationName default and after set
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, GetDurationName_001, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest GetDurationName_001 begin" << std::endl;
    DmsDuration duration;
    std::string ret = duration.GetDurationName();
    EXPECT_EQ(ret, "");
    duration.SetDurationName("testName");
    ret = duration.GetDurationName();
    EXPECT_EQ(ret, "testName");
    DTEST_LOG << "DmsDurationTest GetDurationName_001 end" << std::endl;
}

/**
 * @tc.name: SetBeginTime_002
 * @tc.desc: test SetBeginTime with zero value
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, SetBeginTime_002, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest SetBeginTime_002 begin" << std::endl;
    dmsDuration.SetBeginTime(0);
    int64_t ret = dmsDuration.GetBeginTime();
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsDurationTest SetBeginTime_002 end" << std::endl;
}

/**
 * @tc.name: SetEndTime_002
 * @tc.desc: test SetEndTime with zero value
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, SetEndTime_002, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest SetEndTime_002 begin" << std::endl;
    dmsDuration.SetEndTime(0);
    int64_t ret = dmsDuration.GetEndTime();
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsDurationTest SetEndTime_002 end" << std::endl;
}

/**
 * @tc.name: SetDurationTime_002
 * @tc.desc: test SetDurationTime with large value
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, SetDurationTime_002, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest SetDurationTime_002 begin" << std::endl;
    int64_t largeValue = 999999999;
    dmsDuration.SetDurationTime(largeValue);
    int64_t ret = dmsDuration.GetDurationTime();
    EXPECT_EQ(ret, largeValue);
    DTEST_LOG << "DmsDurationTest SetDurationTime_002 end" << std::endl;
}

/**
 * @tc.name: SetStrTime_002
 * @tc.desc: test SetStrTime with empty string
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, SetStrTime_002, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest SetStrTime_002 begin" << std::endl;
    dmsDuration.SetStrTime("");
    std::string ret = dmsDuration.GetStrTime();
    EXPECT_EQ(ret, "");
    DTEST_LOG << "DmsDurationTest SetStrTime_002 end" << std::endl;
}

/**
 * @tc.name: SetDurationName_002
 * @tc.desc: test SetDurationName with empty string
 * @tc.type: FUNC
 */
HWTEST_F(DmsDurationTest, SetDurationName_002, TestSize.Level3)
{
    DTEST_LOG << "DmsDurationTest SetDurationName_002 begin" << std::endl;
    dmsDuration.SetDurationName("");
    std::string ret = dmsDuration.GetDurationName();
    EXPECT_EQ(ret, "");
    DTEST_LOG << "DmsDurationTest SetDurationName_002 end" << std::endl;
}

/**
 * @tc.name: GetPull_001
 * @tc.desc: test GetPull after SetPull
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetPull_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetPull_001 begin" << std::endl;
    DmsContinueTime::GetInstance().SetPull(true);
    bool ret = DmsContinueTime::GetInstance().GetPull();
    EXPECT_EQ(ret, true);
    DmsContinueTime::GetInstance().SetPull(false);
    ret = DmsContinueTime::GetInstance().GetPull();
    EXPECT_EQ(ret, false);
    DTEST_LOG << "DmsContinueTimeTest GetPull_001 end" << std::endl;
}

/**
 * @tc.name: GetDstInfo_001
 * @tc.desc: test GetDstInfo after Init
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetDstInfo_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetDstInfo_001 begin" << std::endl;
    DmsContinueTime::GetInstance().SetDstBundleName(BUNDLE_NAME);
    DmsContinueTime::GetInstance().SetDstAbilityName(ABILITY_NAME);
    DmsDumperInfo info = DmsContinueTime::GetInstance().GetDstInfo();
    EXPECT_EQ(info.bundleName, BUNDLE_NAME);
    EXPECT_EQ(info.abilityName, ABILITY_NAME);
    DTEST_LOG << "DmsContinueTimeTest GetDstInfo_001 end" << std::endl;
}

/**
 * @tc.name: SetDurationBegin_002
 * @tc.desc: test SetDurationBegin with out of bounds index
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, SetDurationBegin_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest SetDurationBegin_002 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    DmsContinueTime::GetInstance().SetDurationBegin(100, GetTickCount());
    EXPECT_EQ(DmsContinueTime::GetInstance().GetTotalTime(), 0);
    DTEST_LOG << "DmsContinueTimeTest SetDurationBegin_002 end" << std::endl;
}

/**
 * @tc.name: SetDurationEnd_002
 * @tc.desc: test SetDurationEnd with out of bounds index
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, SetDurationEnd_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest SetDurationEnd_002 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    DmsContinueTime::GetInstance().SetDurationEnd(100, GetTickCount());
    EXPECT_EQ(DmsContinueTime::GetInstance().GetTotalTime(), 0);
    DTEST_LOG << "DmsContinueTimeTest SetDurationEnd_002 end" << std::endl;
}

/**
 * @tc.name: SetDurationStrTime_002
 * @tc.desc: test SetDurationStrTime with out of bounds index
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, SetDurationStrTime_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest SetDurationStrTime_002 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    DmsContinueTime::GetInstance().SetDurationStrTime(100, "test");
    EXPECT_EQ(DmsContinueTime::GetInstance().GetTotalTime(), 0);
    DTEST_LOG << "DmsContinueTimeTest SetDurationStrTime_002 end" << std::endl;
}

/**
 * @tc.name: SetSaveDataDurationEnd_002
 * @tc.desc: test SetSaveDataDurationEnd func
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, SetSaveDataDurationEnd_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest SetSaveDataDurationEnd_002 begin" << std::endl;
    int64_t time = GetTickCount();
    DmsContinueTime::GetInstance().SetSaveDataDurationEnd(time);
    DmsDuration ret = DmsContinueTime::GetInstance().GetSaveDataDuration();
    EXPECT_EQ(ret.GetEndTime(), time);
    DTEST_LOG << "DmsContinueTimeTest SetSaveDataDurationEnd_002 end" << std::endl;
}

/**
 * @tc.name: GetSaveDataDuration_001
 * @tc.desc: test GetSaveDataDuration after set begin and end
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetSaveDataDuration_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetSaveDataDuration_001 begin" << std::endl;
    int64_t begin = 1000;
    int64_t end = 2000;
    DmsContinueTime::GetInstance().SetSaveDataDurationBegin(begin);
    DmsContinueTime::GetInstance().SetSaveDataDurationEnd(end);
    DmsDuration ret = DmsContinueTime::GetInstance().GetSaveDataDuration();
    EXPECT_EQ(ret.GetBeginTime(), begin);
    EXPECT_EQ(ret.GetEndTime(), end);
    DTEST_LOG << "DmsContinueTimeTest GetSaveDataDuration_001 end" << std::endl;
}

/**
 * @tc.name: GetAppLaunchTime_003
 * @tc.desc: test GetAppLaunchTime with mismatched bundleName
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetAppLaunchTime_003, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetAppLaunchTime_003 begin" << std::endl;
    DmsContinueTime::GetInstance().SetStartAbilityTime(BUNDLE_NAME, GetTickCount());
    int64_t ret = DmsContinueTime::GetInstance().GetAppLaunchTime("wrongBundle");
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsContinueTimeTest GetAppLaunchTime_003 end" << std::endl;
}

/**
 * @tc.name: GetTotalTime_001
 * @tc.desc: test GetTotalTime after Init
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetTotalTime_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetTotalTime_001 begin" << std::endl;
    int64_t ret = DmsContinueTime::GetInstance().GetTotalTime();
    EXPECT_EQ(ret, 0);
    DTEST_LOG << "DmsContinueTimeTest GetTotalTime_001 end" << std::endl;
}

/**
 * @tc.name: GetTotalTime_002
 * @tc.desc: test GetTotalTime with set durations
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, GetTotalTime_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest GetTotalTime_002 begin" << std::endl;
    int64_t begin = 1000;
    int64_t end = 2000;
    DmsContinueTime::GetInstance().SetDurationBegin(DMSDURATION_TOTALTIME, begin);
    DmsContinueTime::GetInstance().SetDurationEnd(DMSDURATION_TOTALTIME, end);
    int64_t ret = DmsContinueTime::GetInstance().GetTotalTime();
    EXPECT_EQ(ret, end - begin);
    DTEST_LOG << "DmsContinueTimeTest GetTotalTime_002 end" << std::endl;
}

/**
 * @tc.name: WriteDurationInfo_002
 * @tc.desc: test WriteDurationInfo with set values
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, WriteDurationInfo_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest WriteDurationInfo_002 begin" << std::endl;
    DmsDuration duration(1000, 2000, "testDuration");
    std::string ret = DmsContinueTime::GetInstance().WriteDurationInfo(duration);
    EXPECT_NE(ret, "");
    DTEST_LOG << "DmsContinueTimeTest WriteDurationInfo_002 end" << std::endl;
}

/**
 * @tc.name: ReadDurationInfo_002
 * @tc.desc: test ReadDurationInfo with null input
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, ReadDurationInfo_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest ReadDurationInfo_002 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    DmsContinueTime::GetInstance().SetSaveDataDurationBegin(1000);
    DmsContinueTime::GetInstance().SetSaveDataDurationEnd(2000);
    DmsContinueTime::GetInstance().ReadDurationInfo(nullptr);
    EXPECT_EQ(DmsContinueTime::GetInstance().GetSaveDataDuration().GetBeginTime(), 1000);
    EXPECT_EQ(DmsContinueTime::GetInstance().GetSaveDataDuration().GetEndTime(), 2000);
    DTEST_LOG << "DmsContinueTimeTest ReadDurationInfo_002 end" << std::endl;
}

/**
 * @tc.name: ReadDurationInfo_003
 * @tc.desc: test ReadDurationInfo with invalid JSON
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, ReadDurationInfo_003, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest ReadDurationInfo_003 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    DmsContinueTime::GetInstance().SetSaveDataDurationBegin(1000);
    DmsContinueTime::GetInstance().SetSaveDataDurationEnd(2000);
    DmsContinueTime::GetInstance().ReadDurationInfo("invalid json");
    EXPECT_EQ(DmsContinueTime::GetInstance().GetSaveDataDuration().GetBeginTime(), 1000);
    EXPECT_EQ(DmsContinueTime::GetInstance().GetSaveDataDuration().GetEndTime(), 2000);
    DTEST_LOG << "DmsContinueTimeTest ReadDurationInfo_003 end" << std::endl;
}

/**
 * @tc.name: WriteDstInfo_002
 * @tc.desc: test WriteDstInfo with set values
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, WriteDstInfo_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest WriteDstInfo_002 begin" << std::endl;
    std::string ret = DmsContinueTime::GetInstance().WriteDstInfo(BUNDLE_NAME, ABILITY_NAME);
    EXPECT_NE(ret, "");
    DTEST_LOG << "DmsContinueTimeTest WriteDstInfo_002 end" << std::endl;
}

/**
 * @tc.name: ReadDstInfo_002
 * @tc.desc: test ReadDstInfo with null input
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, ReadDstInfo_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest ReadDstInfo_002 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    DmsContinueTime::GetInstance().ReadDstInfo(nullptr);
    EXPECT_EQ(DmsContinueTime::GetInstance().GetDstInfo().bundleName, "");
    DTEST_LOG << "DmsContinueTimeTest ReadDstInfo_002 end" << std::endl;
}

/**
 * @tc.name: ReadDstInfo_003
 * @tc.desc: test ReadDstInfo with invalid JSON
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, ReadDstInfo_003, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest ReadDstInfo_003 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    DmsContinueTime::GetInstance().ReadDstInfo("invalid json");
    EXPECT_EQ(DmsContinueTime::GetInstance().GetDstInfo().bundleName, "");
    DTEST_LOG << "DmsContinueTimeTest ReadDstInfo_003 end" << std::endl;
}

/**
 * @tc.name: ShowInfo_002
 * @tc.desc: test ShowInfo after AppendInfo
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueTimeTest, ShowInfo_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueTimeTest ShowInfo_002 begin" << std::endl;
    DmsContinueTime::GetInstance().SetPull(true);
    DmsContinueTime::GetInstance().SetSrcBundleName(BUNDLE_NAME);
    DmsContinueTime::GetInstance().AppendInfo();
    std::string result;
    DmsContinueTime::GetInstance().ShowInfo(result);
    EXPECT_NE(result, "");
    DTEST_LOG << "DmsContinueTimeTest ShowInfo_002 end" << std::endl;
}
}
}