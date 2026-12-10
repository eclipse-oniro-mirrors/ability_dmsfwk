/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "dms_hianalytics_report_test.h"
#include "dsched_continue.h"
#include "dtbschedmgr_log.h"
#include "mission/notification/dms_continue_recommend_info.h"
#include "../mock/dnetwork_adapter_mock.h"


using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
constexpr int32_t ONE = 1;
const std::string LOCAL_NETWORK_ID = "localNetworkId";

}

void DmsHiAnalyticsReportTest::SetUpTestCase()
{
    DTEST_LOG << "DmsHiAnalyticsReportTest::SetUpTestCase" << std::endl;
}

void DmsHiAnalyticsReportTest::TearDownTestCase()
{
    DTEST_LOG << "DmsHiAnalyticsReportTest::TearDownTestCase" << std::endl;
}

void DmsHiAnalyticsReportTest::TearDown()
{
    DTEST_LOG << "DmsHiAnalyticsReportTest::TearDown" << std::endl;
    IDnetworkAdapter::netAdapter = nullptr;
}

void DmsHiAnalyticsReportTest::SetUp()
{
    DTEST_LOG << "DmsHiAnalyticsReportTest::SetUp" << std::endl;
    DistributedHardware::DmDeviceInfo dmInfo = {};
    strncpy_s(dmInfo.networkId, sizeof(dmInfo.networkId),
        LOCAL_NETWORK_ID.c_str(), LOCAL_NETWORK_ID.length());
    auto mockAdapter = std::make_shared<testing::NiceMock<DnetworkAdapterMock>>();
    ON_CALL(*mockAdapter, GetLocalBasicInfo(_)).WillByDefault(
        DoAll(SetArgReferee<0>(dmInfo), Return(true)));
    IDnetworkAdapter::netAdapter = mockAdapter;
}

/**
 * @tc.name: PublishRecommendInfo_001
 * @tc.desc: check PublishRecommendInfo
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishRecommendInfo_001, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_001 begin" << std::endl;
    ContinueRecommendInfo info;
    int32_t ret = DmsHiAnalyticsReport::PublishRecommendInfo(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_001 end" << std::endl;
}

/**
 * @tc.name: PublishContinueEvent_001
 * @tc.desc: check PublishContinueEvent
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishContinueEvent_001, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_001 begin" << std::endl;
    DSchedContinueInfo info;
    int32_t ret = DmsHiAnalyticsReport::PublishContinueEvent(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_001 end" << std::endl;
}

/**
 * @tc.name: PublishRecommendInfo_002
 * @tc.desc: check PublishRecommendInfo with filled srcBundleName
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishRecommendInfo_002, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_002 begin" << std::endl;
    ContinueRecommendInfo info;
    info.srcBundleName_ = "com.test.bundle";
    int32_t ret = DmsHiAnalyticsReport::PublishRecommendInfo(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_002 end" << std::endl;
}

/**
 * @tc.name: PublishRecommendInfo_003
 * @tc.desc: check PublishRecommendInfo with filled continueType
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishRecommendInfo_003, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_003 begin" << std::endl;
    ContinueRecommendInfo info;
    info.continueType_ = "testContinueType";
    int32_t ret = DmsHiAnalyticsReport::PublishRecommendInfo(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_003 end" << std::endl;
}

/**
 * @tc.name: PublishRecommendInfo_004
 * @tc.desc: check PublishRecommendInfo with one candidate
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishRecommendInfo_004, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_004 begin" << std::endl;
    ContinueRecommendInfo info;
    info.srcBundleName_ = "com.test.bundle";
    ContinueCandidate candidate;
    candidate.deviceId_ = "device1";
    candidate.dstBundleName_ = "com.test.dst";
    info.candidates_.push_back(candidate);
    int32_t ret = DmsHiAnalyticsReport::PublishRecommendInfo(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_004 end" << std::endl;
}

/**
 * @tc.name: PublishRecommendInfo_005
 * @tc.desc: check PublishRecommendInfo with multiple candidates
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishRecommendInfo_005, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_005 begin" << std::endl;
    ContinueRecommendInfo info;
    info.srcBundleName_ = "com.test.bundle";
    ContinueCandidate candidate1;
    candidate1.deviceId_ = "device1";
    candidate1.dstBundleName_ = "com.test.dst1";
    ContinueCandidate candidate2;
    candidate2.deviceId_ = "device2";
    candidate2.dstBundleName_ = "com.test.dst2";
    info.candidates_.push_back(candidate1);
    info.candidates_.push_back(candidate2);
    int32_t ret = DmsHiAnalyticsReport::PublishRecommendInfo(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_005 end" << std::endl;
}

/**
 * @tc.name: PublishRecommendInfo_006
 * @tc.desc: check PublishRecommendInfo with different userId
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishRecommendInfo_006, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_006 begin" << std::endl;
    ContinueRecommendInfo info;
    info.userId_ = 200;
    int32_t ret = DmsHiAnalyticsReport::PublishRecommendInfo(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_006 end" << std::endl;
}

/**
 * @tc.name: PublishRecommendInfo_007
 * @tc.desc: check PublishRecommendInfo with state set
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishRecommendInfo_007, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_007 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 0;
    int32_t ret = DmsHiAnalyticsReport::PublishRecommendInfo(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_007 end" << std::endl;
}

/**
 * @tc.name: PublishRecommendInfo_008
 * @tc.desc: check PublishRecommendInfo with all fields filled
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishRecommendInfo_008, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_008 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 1;
    info.srcBundleName_ = "com.test.bundle";
    info.continueType_ = "continueType";
    info.userId_ = 100;
    ContinueCandidate candidate;
    candidate.deviceId_ = "deviceId";
    candidate.dstBundleName_ = "com.test.dst";
    info.candidates_.push_back(candidate);
    int32_t ret = DmsHiAnalyticsReport::PublishRecommendInfo(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_008 end" << std::endl;
}

/**
 * @tc.name: PublishContinueEvent_002
 * @tc.desc: check PublishContinueEvent with filled info using constructor
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishContinueEvent_002, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_002 begin" << std::endl;
    DSchedContinueInfo info("srcDevice", "srcBundle", "dstDevice", "dstBundle", "continueType");
    int32_t ret = DmsHiAnalyticsReport::PublishContinueEvent(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_002 end" << std::endl;
}

/**
 * @tc.name: PublishContinueEvent_003
 * @tc.desc: check PublishContinueEvent with different continueType
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishContinueEvent_003, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_003 begin" << std::endl;
    DSchedContinueInfo info("src", "bundle1", "dst", "bundle2", "differentType");
    int32_t ret = DmsHiAnalyticsReport::PublishContinueEvent(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_003 end" << std::endl;
}

/**
 * @tc.name: PublishContinueEvent_004
 * @tc.desc: check PublishContinueEvent with empty fields
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishContinueEvent_004, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_004 begin" << std::endl;
    DSchedContinueInfo info("", "", "", "", "");
    int32_t ret = DmsHiAnalyticsReport::PublishContinueEvent(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_004 end" << std::endl;
}

/**
 * @tc.name: PublishContinueEvent_005
 * @tc.desc: check PublishContinueEvent with missionId constructor
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishContinueEvent_005, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_005 begin" << std::endl;
    DSchedContinueInfo info("srcDevice", "dstDevice", 100);
    int32_t ret = DmsHiAnalyticsReport::PublishContinueEvent(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_005 end" << std::endl;
}

/**
 * @tc.name: PublishContinueEvent_006
 * @tc.desc: check PublishContinueEvent with long strings
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishContinueEvent_006, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_006 begin" << std::endl;
    std::string longStr(100, 'a');
    DSchedContinueInfo info(longStr, longStr, longStr, longStr, longStr);
    int32_t ret = DmsHiAnalyticsReport::PublishContinueEvent(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_006 end" << std::endl;
}

/**
 * @tc.name: PublishContinueEvent_007
 * @tc.desc: check PublishContinueEvent with special characters
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishContinueEvent_007, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_007 begin" << std::endl;
    DSchedContinueInfo info("src@dev", "src#bundle", "dst@dev", "dst#bundle", "type$1");
    int32_t ret = DmsHiAnalyticsReport::PublishContinueEvent(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishContinueEvent_007 end" << std::endl;
}

/**
 * @tc.name: PublishRecommendInfo_009
 * @tc.desc: check PublishRecommendInfo with empty srcBundleName
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishRecommendInfo_009, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_009 begin" << std::endl;
    ContinueRecommendInfo info;
    info.srcBundleName_ = "";
    info.continueType_ = "testType";
    int32_t ret = DmsHiAnalyticsReport::PublishRecommendInfo(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_009 end" << std::endl;
}

/**
 * @tc.name: PublishRecommendInfo_010
 * @tc.desc: check PublishRecommendInfo with candidate having empty fields
 * @tc.type: FUNC
 */
HWTEST_F(DmsHiAnalyticsReportTest, PublishRecommendInfo_010, TestSize.Level3)
{
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_010 begin" << std::endl;
    ContinueRecommendInfo info;
    info.srcBundleName_ = "com.test.bundle";
    ContinueCandidate candidate;
    candidate.deviceId_ = "";
    candidate.dstBundleName_ = "";
    info.candidates_.push_back(candidate);
    int32_t ret = DmsHiAnalyticsReport::PublishRecommendInfo(info);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    DTEST_LOG << "DmsHiAnalyticsReportTest PublishRecommendInfo_010 end" << std::endl;
}
}
}
