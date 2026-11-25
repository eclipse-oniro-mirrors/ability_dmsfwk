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

#include "dms_continue_recommend_info_test.h"

#include "dtbschedmgr_log.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const int32_t WAITTIME = 2000;
}

void DmsContinueRecommendInfoTest::SetUpTestCase()
{
    DTEST_LOG << "DmsContinueRecommendInfoTest::SetUpTestCase" << std::endl;
}

void DmsContinueRecommendInfoTest::TearDownTestCase()
{
    DTEST_LOG << "DmsContinueRecommendInfoTest::TearDownTestCase" << std::endl;
}

void DmsContinueRecommendInfoTest::SetUp()
{
    DTEST_LOG << "DmsContinueRecommendInfoTest::SetUp" << std::endl;
}

void DmsContinueRecommendInfoTest::TearDown()
{
    usleep(WAITTIME);
    DTEST_LOG << "DmsContinueRecommendInfoTest::TearDown" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_001
 * @tc.desc: test MarshalCandidates with default empty candidates
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, MarshalCandidates_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidates_001 begin" << std::endl;
    ContinueRecommendInfo info;
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("Candidates"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidates_001 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_002
 * @tc.desc: test MarshalCandidates with one candidate having valid fields
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, MarshalCandidates_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidates_002 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "test_device_id_123";
    candidate.dstBundleName_ = "com.test.bundle";
    info.candidates_.push_back(candidate);
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("test_device_id_123"), std::string::npos);
    EXPECT_NE(ret.find("com.test.bundle"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidates_002 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_003
 * @tc.desc: test MarshalCandidates with multiple candidates
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, MarshalCandidates_003, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidates_003 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate1;
    candidate1.deviceId_ = "device_one";
    candidate1.dstBundleName_ = "bundle_one";
    info.candidates_.push_back(candidate1);

    ContinueCandidate candidate2;
    candidate2.deviceId_ = "device_two";
    candidate2.dstBundleName_ = "bundle_two";
    info.candidates_.push_back(candidate2);

    ContinueCandidate candidate3;
    candidate3.deviceId_ = "device_three";
    candidate3.dstBundleName_ = "bundle_three";
    info.candidates_.push_back(candidate3);

    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("device_one"), std::string::npos);
    EXPECT_NE(ret.find("device_two"), std::string::npos);
    EXPECT_NE(ret.find("device_three"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidates_003 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_004
 * @tc.desc: test MarshalCandidates with candidates having empty fields
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, MarshalCandidates_004, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidates_004 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "";
    candidate.dstBundleName_ = "";
    info.candidates_.push_back(candidate);
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidates_004 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_001
 * @tc.desc: test MarshalCandidate with valid fields
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, MarshalCandidate_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidate_001 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "device_id_valid";
    candidate.dstBundleName_ = "com.example.app";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("DeviceId"), std::string::npos);
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    EXPECT_NE(ret.find("device_id_valid"), std::string::npos);
    EXPECT_NE(ret.find("com.example.app"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidate_001 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_002
 * @tc.desc: test MarshalCandidate with empty fields
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, MarshalCandidate_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidate_002 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "";
    candidate.dstBundleName_ = "";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidate_002 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_003
 * @tc.desc: test MarshalCandidate with long device id string
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, MarshalCandidate_003, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidate_003 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = std::string(256, 'x');
    candidate.dstBundleName_ = "com.test.longdevice";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("com.test.longdevice"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoTest MarshalCandidate_003 end" << std::endl;
}

/**
 * @tc.name: ToString_001
 * @tc.desc: test ToString with default values
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, ToString_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest ToString_001 begin" << std::endl;
    ContinueRecommendInfo info;
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("State:"), std::string::npos);
    EXPECT_NE(ret.find("SrcBundleName:"), std::string::npos);
    EXPECT_NE(ret.find("ContinueType:"), std::string::npos);
    EXPECT_NE(ret.find("UserId:"), std::string::npos);
    EXPECT_NE(ret.find("Candidates:"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoTest ToString_001 end" << std::endl;
}

/**
 * @tc.name: ToString_002
 * @tc.desc: test ToString with custom field values
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, ToString_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest ToString_002 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 1;
    info.srcBundleName_ = "com.test.source";
    info.continueType_ = "CONTINUE";
    info.userId_ = 200;
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("com.test.source"), std::string::npos);
    EXPECT_NE(ret.find("CONTINUE"), std::string::npos);
    EXPECT_NE(ret.find("200"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoTest ToString_002 end" << std::endl;
}

/**
 * @tc.name: ToString_003
 * @tc.desc: test ToString with candidates populated
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, ToString_003, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest ToString_003 begin" << std::endl;
    ContinueRecommendInfo info;
    info.srcBundleName_ = "com.test.source";
    ContinueCandidate candidate;
    candidate.deviceId_ = "device_id_for_tostring";
    candidate.dstBundleName_ = "com.test.dst";
    info.candidates_.push_back(candidate);
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("DeviceId"), std::string::npos);
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    EXPECT_NE(ret.find("com.test.dst"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoTest ToString_003 end" << std::endl;
}

/**
 * @tc.name: ToString_004
 * @tc.desc: test ToString with multiple candidates
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, ToString_004, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest ToString_004 begin" << std::endl;
    ContinueRecommendInfo info;
    for (int32_t i = 0; i < 5; i++) {
        ContinueCandidate candidate;
        candidate.deviceId_ = "device_" + std::to_string(i);
        candidate.dstBundleName_ = "bundle_" + std::to_string(i);
        info.candidates_.push_back(candidate);
    }
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    for (int32_t i = 0; i < 5; i++) {
        EXPECT_NE(ret.find("bundle_" + std::to_string(i)), std::string::npos);
    }
    DTEST_LOG << "DmsContinueRecommendInfoTest ToString_004 end" << std::endl;
}

/**
 * @tc.name: DefaultValues_001
 * @tc.desc: test default values of ContinueRecommendInfo members
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoTest, DefaultValues_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoTest DefaultValues_001 begin" << std::endl;
    ContinueRecommendInfo info;
    EXPECT_EQ(info.state_, -1);
    EXPECT_EQ(info.srcBundleName_, "");
    EXPECT_EQ(info.continueType_, "");
    EXPECT_EQ(info.userId_, 100);
    EXPECT_EQ(static_cast<int32_t>(info.candidates_.size()), 0);
    DTEST_LOG << "DmsContinueRecommendInfoTest DefaultValues_001 end" << std::endl;
}

} // namespace DistributedSchedule
} // namespace OHOS
