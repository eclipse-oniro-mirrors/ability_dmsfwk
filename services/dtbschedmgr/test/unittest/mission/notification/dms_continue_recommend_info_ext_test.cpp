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

#include "gtest/gtest.h"

#include <cstdint>
#include <limits>
#include <string>
#include <vector>

#include "mission/notification/dms_continue_recommend_info.h"
#include "dtbschedmgr_log.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const int32_t WAITTIME = 2000;
}

class DmsContinueRecommendInfoExtTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        DTEST_LOG << "DmsContinueRecommendInfoExtTest::SetUpTestCase" << std::endl;
    }
    static void TearDownTestCase()
    {
        DTEST_LOG << "DmsContinueRecommendInfoExtTest::TearDownTestCase" << std::endl;
    }
    void SetUp()
    {
        DTEST_LOG << "DmsContinueRecommendInfoExtTest::SetUp" << std::endl;
    }
    void TearDown()
    {
        usleep(WAITTIME);
        DTEST_LOG << "DmsContinueRecommendInfoExtTest::TearDown" << std::endl;
    }
};

/**
 * @tc.name: MarshalCandidates_ext_001
 * @tc.desc: test MarshalCandidates with 100 candidates
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidates_ext_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_001 begin" << std::endl;
    ContinueRecommendInfo info;
    for (int32_t i = 0; i < 100; i++) {
        ContinueCandidate candidate;
        candidate.deviceId_ = "device_" + std::to_string(i);
        candidate.dstBundleName_ = "bundle_" + std::to_string(i);
        info.candidates_.push_back(candidate);
    }
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("Candidates"), std::string::npos);
    EXPECT_NE(ret.find("device_0"), std::string::npos);
    EXPECT_NE(ret.find("device_99"), std::string::npos);
    EXPECT_NE(ret.find("bundle_0"), std::string::npos);
    EXPECT_NE(ret.find("bundle_99"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_001 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_ext_002
 * @tc.desc: test MarshalCandidates with 200 candidates stress test
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidates_ext_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_002 begin" << std::endl;
    ContinueRecommendInfo info;
    for (int32_t i = 0; i < 200; i++) {
        ContinueCandidate candidate;
        candidate.deviceId_ = "dev" + std::to_string(i);
        candidate.dstBundleName_ = "pkg" + std::to_string(i);
        info.candidates_.push_back(candidate);
    }
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("dev0"), std::string::npos);
    EXPECT_NE(ret.find("dev199"), std::string::npos);
    EXPECT_NE(ret.find("pkg0"), std::string::npos);
    EXPECT_NE(ret.find("pkg199"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_002 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_ext_003
 * @tc.desc: test MarshalCandidates with special characters in device IDs
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidates_ext_003, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_003 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "dev!@#$%^&*()";
    candidate.dstBundleName_ = "com.test.bundle";
    info.candidates_.push_back(candidate);
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("com.test.bundle"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_003 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_ext_004
 * @tc.desc: test MarshalCandidates with special characters in bundle names
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidates_ext_004, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_004 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "device_id_normal";
    candidate.dstBundleName_ = "com.test+special_123";
    info.candidates_.push_back(candidate);
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("device_id_normal"), std::string::npos);
    EXPECT_NE(ret.find("com.test"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_004 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_ext_005
 * @tc.desc: test MarshalCandidates with identical device IDs across candidates
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidates_ext_005, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_005 begin" << std::endl;
    ContinueRecommendInfo info;
    for (int32_t i = 0; i < 5; i++) {
        ContinueCandidate candidate;
        candidate.deviceId_ = "same_device_id";
        candidate.dstBundleName_ = "bundle_" + std::to_string(i);
        info.candidates_.push_back(candidate);
    }
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("same_device_id"), std::string::npos);
    for (int32_t i = 0; i < 5; i++) {
        EXPECT_NE(ret.find("bundle_" + std::to_string(i)), std::string::npos);
    }
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_005 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_ext_006
 * @tc.desc: test MarshalCandidates with mix of empty and non-empty candidates
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidates_ext_006, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_006 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate emptyCandidate;
    emptyCandidate.deviceId_ = "";
    emptyCandidate.dstBundleName_ = "";
    info.candidates_.push_back(emptyCandidate);

    ContinueCandidate filledCandidate;
    filledCandidate.deviceId_ = "device_filled";
    filledCandidate.dstBundleName_ = "bundle_filled";
    info.candidates_.push_back(filledCandidate);

    ContinueCandidate partialCandidate;
    partialCandidate.deviceId_ = "device_partial";
    partialCandidate.dstBundleName_ = "";
    info.candidates_.push_back(partialCandidate);

    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("device_filled"), std::string::npos);
    EXPECT_NE(ret.find("bundle_filled"), std::string::npos);
    EXPECT_NE(ret.find("device_partial"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_006 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_ext_007
 * @tc.desc: test MarshalCandidates with very long strings in candidates
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidates_ext_007, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_007 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = std::string(512, 'd');
    candidate.dstBundleName_ = std::string(512, 'b');
    info.candidates_.push_back(candidate);
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("Candidates"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_007 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_001
 * @tc.desc: test MarshalCandidate with unicode-like multi-byte characters
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_001 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "\xe4\xb8\xad\xe6\x96\x87";
    candidate.dstBundleName_ = "com.unicode.test";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("DeviceId"), std::string::npos);
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    EXPECT_NE(ret.find("com.unicode.test"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_001 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_002
 * @tc.desc: test MarshalCandidate with very long device ID (512 chars)
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_002 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = std::string(512, 'x');
    candidate.dstBundleName_ = "com.test.longid";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("DeviceId"), std::string::npos);
    EXPECT_NE(ret.find("com.test.longid"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_002 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_003
 * @tc.desc: test MarshalCandidate with very long bundle name (512 chars)
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_003, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_003 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "device_id_short";
    candidate.dstBundleName_ = std::string(512, 'y');
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    EXPECT_NE(ret.find("device_id_short"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_003 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_004
 * @tc.desc: test MarshalCandidate with JSON special characters
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_004, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_004 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "dev\"quote\\backslash";
    candidate.dstBundleName_ = "bundle{brace}[bracket]";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("DeviceId"), std::string::npos);
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_004 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_005
 * @tc.desc: test MarshalCandidate with both fields populated
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_005, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_005 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "123456789abcdef";
    candidate.dstBundleName_ = "com.example.myapp";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("123456789abcdef"), std::string::npos);
    EXPECT_NE(ret.find("com.example.myapp"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_005 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_006
 * @tc.desc: test MarshalCandidate with numeric strings only
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_006, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_006 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "123456789";
    candidate.dstBundleName_ = "987654321";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("123456789"), std::string::npos);
    EXPECT_NE(ret.find("987654321"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_006 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_007
 * @tc.desc: test MarshalCandidate with whitespace characters
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_007, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_007 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "dev\ttab\nnewline space";
    candidate.dstBundleName_ = "bundle space test";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("DeviceId"), std::string::npos);
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_007 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_008
 * @tc.desc: test MarshalCandidate with single character fields
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_008, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_008 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "a";
    candidate.dstBundleName_ = "b";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("DeviceId"), std::string::npos);
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_008 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_001
 * @tc.desc: test ToString with state value 0
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_001 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 0;
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("State: 0"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_001 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_002
 * @tc.desc: test ToString with state value 1
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_002 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 1;
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("State: 1"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_002 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_003
 * @tc.desc: test ToString with state value 100
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_003, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_003 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 100;
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("State: 100"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_003 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_004
 * @tc.desc: test ToString with state value -100
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_004, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_004 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = -100;
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("State: -100"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_004 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_005
 * @tc.desc: test ToString with very large userId
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_005, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_005 begin" << std::endl;
    ContinueRecommendInfo info;
    info.userId_ = 999999999;
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("UserId: 999999999"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_005 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_006
 * @tc.desc: test ToString with negative userId
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_006, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_006 begin" << std::endl;
    ContinueRecommendInfo info;
    info.userId_ = -1;
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("UserId: -1"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_006 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_007
 * @tc.desc: test ToString with extremely long srcBundleName
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_007, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_007 begin" << std::endl;
    ContinueRecommendInfo info;
    info.srcBundleName_ = std::string(1024, 's');
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("SrcBundleName:"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_007 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_008
 * @tc.desc: test ToString with long continueType
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_008, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_008 begin" << std::endl;
    ContinueRecommendInfo info;
    info.continueType_ = std::string(256, 't');
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("ContinueType:"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_008 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_009
 * @tc.desc: test ToString with state INT32_MAX
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_009, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_009 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = std::numeric_limits<int32_t>::max();
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("State:"), std::string::npos);
    EXPECT_NE(ret.find(std::to_string(std::numeric_limits<int32_t>::max())), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_009 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_010
 * @tc.desc: test ToString with state INT32_MIN
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_010, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_010 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = std::numeric_limits<int32_t>::min();
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("State:"), std::string::npos);
    EXPECT_NE(ret.find(std::to_string(std::numeric_limits<int32_t>::min())), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_010 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_011
 * @tc.desc: test ToString with all fields set to non-default values
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_011, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_011 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 42;
    info.srcBundleName_ = "com.test.allfields";
    info.continueType_ = "CONTINUE_TYPE_A";
    info.userId_ = 500;
    ContinueCandidate candidate;
    candidate.deviceId_ = "device_all_fields";
    candidate.dstBundleName_ = "com.test.dst_all";
    info.candidates_.push_back(candidate);
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("State: 42"), std::string::npos);
    EXPECT_NE(ret.find("com.test.allfields"), std::string::npos);
    EXPECT_NE(ret.find("CONTINUE_TYPE_A"), std::string::npos);
    EXPECT_NE(ret.find("UserId: 500"), std::string::npos);
    EXPECT_NE(ret.find("com.test.dst_all"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_011 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_012
 * @tc.desc: test ToString with candidates having long strings
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_012, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_012 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = std::string(256, 'd');
    candidate.dstBundleName_ = std::string(256, 'b');
    info.candidates_.push_back(candidate);
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("Candidates:"), std::string::npos);
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_012 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_013
 * @tc.desc: test ToString with empty candidates list
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_013, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_013 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 5;
    info.srcBundleName_ = "com.empty.candidates";
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("State: 5"), std::string::npos);
    EXPECT_NE(ret.find("com.empty.candidates"), std::string::npos);
    EXPECT_NE(ret.find("Candidates: "), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_013 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_014
 * @tc.desc: test ToString with multiple candidates
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_014, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_014 begin" << std::endl;
    ContinueRecommendInfo info;
    for (int32_t i = 0; i < 10; i++) {
        ContinueCandidate candidate;
        candidate.deviceId_ = "dev_" + std::to_string(i);
        candidate.dstBundleName_ = "bun_" + std::to_string(i);
        info.candidates_.push_back(candidate);
    }
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    for (int32_t i = 0; i < 10; i++) {
        EXPECT_NE(ret.find("bun_" + std::to_string(i)), std::string::npos);
    }
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_014 end" << std::endl;
}

/**
 * @tc.name: DefaultValues_ext_001
 * @tc.desc: test ContinueCandidate default values
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, DefaultValues_ext_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest DefaultValues_ext_001 begin" << std::endl;
    ContinueCandidate candidate;
    EXPECT_EQ(candidate.deviceId_, "");
    EXPECT_EQ(candidate.dstBundleName_, "");
    DTEST_LOG << "DmsContinueRecommendInfoExtTest DefaultValues_ext_001 end" << std::endl;
}

/**
 * @tc.name: DefaultValues_ext_002
 * @tc.desc: test ContinueRecommendInfo default values verification
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, DefaultValues_ext_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest DefaultValues_ext_002 begin" << std::endl;
    ContinueRecommendInfo info;
    EXPECT_EQ(info.state_, -1);
    EXPECT_EQ(info.srcBundleName_, "");
    EXPECT_EQ(info.continueType_, "");
    EXPECT_EQ(info.userId_, 100);
    EXPECT_EQ(static_cast<int32_t>(info.candidates_.size()), 0);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest DefaultValues_ext_002 end" << std::endl;
}

/**
 * @tc.name: CopySemantics_ext_001
 * @tc.desc: test ContinueRecommendInfo copy constructor
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, CopySemantics_ext_001, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest CopySemantics_ext_001 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 10;
    info.srcBundleName_ = "com.copy.src";
    info.continueType_ = "COPY_TYPE";
    info.userId_ = 300;
    ContinueCandidate candidate;
    candidate.deviceId_ = "copy_device";
    candidate.dstBundleName_ = "com.copy.dst";
    info.candidates_.push_back(candidate);

    ContinueRecommendInfo copiedInfo(info);
    EXPECT_EQ(copiedInfo.state_, 10);
    EXPECT_EQ(copiedInfo.srcBundleName_, "com.copy.src");
    EXPECT_EQ(copiedInfo.continueType_, "COPY_TYPE");
    EXPECT_EQ(copiedInfo.userId_, 300);
    EXPECT_EQ(static_cast<int32_t>(copiedInfo.candidates_.size()), 1);
    EXPECT_EQ(copiedInfo.candidates_[0].deviceId_, "copy_device");
    EXPECT_EQ(copiedInfo.candidates_[0].dstBundleName_, "com.copy.dst");
    DTEST_LOG << "DmsContinueRecommendInfoExtTest CopySemantics_ext_001 end" << std::endl;
}

/**
 * @tc.name: CopySemantics_ext_002
 * @tc.desc: test ContinueCandidate copy constructor
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, CopySemantics_ext_002, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest CopySemantics_ext_002 begin" << std::endl;
    ContinueCandidate candidate;
    candidate.deviceId_ = "original_device";
    candidate.dstBundleName_ = "com.original.bundle";
    ContinueCandidate copiedCandidate(candidate);
    EXPECT_EQ(copiedCandidate.deviceId_, "original_device");
    EXPECT_EQ(copiedCandidate.dstBundleName_, "com.original.bundle");
    DTEST_LOG << "DmsContinueRecommendInfoExtTest CopySemantics_ext_002 end" << std::endl;
}

/**
 * @tc.name: CopySemantics_ext_003
 * @tc.desc: test ContinueRecommendInfo assignment operator
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, CopySemantics_ext_003, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest CopySemantics_ext_003 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 20;
    info.srcBundleName_ = "com.assign.src";
    info.continueType_ = "ASSIGN_TYPE";
    info.userId_ = 400;
    ContinueCandidate candidate;
    candidate.deviceId_ = "assign_device";
    candidate.dstBundleName_ = "com.assign.dst";
    info.candidates_.push_back(candidate);

    ContinueRecommendInfo assignedInfo;
    assignedInfo = info;
    EXPECT_EQ(assignedInfo.state_, 20);
    EXPECT_EQ(assignedInfo.srcBundleName_, "com.assign.src");
    EXPECT_EQ(assignedInfo.continueType_, "ASSIGN_TYPE");
    EXPECT_EQ(assignedInfo.userId_, 400);
    EXPECT_EQ(static_cast<int32_t>(assignedInfo.candidates_.size()), 1);
    EXPECT_EQ(assignedInfo.candidates_[0].deviceId_, "assign_device");
    EXPECT_EQ(assignedInfo.candidates_[0].dstBundleName_, "com.assign.dst");
    DTEST_LOG << "DmsContinueRecommendInfoExtTest CopySemantics_ext_003 end" << std::endl;
}

/**
 * @tc.name: CopySemantics_ext_004
 * @tc.desc: test ContinueCandidate assignment operator
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, CopySemantics_ext_004, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest CopySemantics_ext_004 begin" << std::endl;
    ContinueCandidate candidate;
    candidate.deviceId_ = "src_device";
    candidate.dstBundleName_ = "com.src.bundle";
    ContinueCandidate assignedCandidate;
    assignedCandidate = candidate;
    EXPECT_EQ(assignedCandidate.deviceId_, "src_device");
    EXPECT_EQ(assignedCandidate.dstBundleName_, "com.src.bundle");
    DTEST_LOG << "DmsContinueRecommendInfoExtTest CopySemantics_ext_004 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_009
 * @tc.desc: test MarshalCandidate with empty deviceId and non-empty bundleName
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_009, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_009 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "";
    candidate.dstBundleName_ = "com.test.onlybundle";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("DeviceId"), std::string::npos);
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    EXPECT_NE(ret.find("com.test.onlybundle"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_009 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_010
 * @tc.desc: test MarshalCandidate with non-empty deviceId and empty bundleName
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_010, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_010 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "only_device_id";
    candidate.dstBundleName_ = "";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("DeviceId"), std::string::npos);
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    EXPECT_NE(ret.find("only_device_id"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_010 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_ext_008
 * @tc.desc: test MarshalCandidates with candidates having identical bundle names
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidates_ext_008, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_008 begin" << std::endl;
    ContinueRecommendInfo info;
    for (int32_t i = 0; i < 5; i++) {
        ContinueCandidate candidate;
        candidate.deviceId_ = "device_" + std::to_string(i);
        candidate.dstBundleName_ = "same_bundle_name";
        info.candidates_.push_back(candidate);
    }
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("same_bundle_name"), std::string::npos);
    for (int32_t i = 0; i < 5; i++) {
        EXPECT_NE(ret.find("device_" + std::to_string(i)), std::string::npos);
    }
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_008 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_ext_009
 * @tc.desc: test MarshalCandidates returns valid JSON structure
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidates_ext_009, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_009 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "json_test_device";
    candidate.dstBundleName_ = "com.json.test";
    info.candidates_.push_back(candidate);
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("{"), std::string::npos);
    EXPECT_NE(ret.find("}"), std::string::npos);
    EXPECT_NE(ret.find("Candidates"), std::string::npos);
    EXPECT_NE(ret.find("DeviceId"), std::string::npos);
    EXPECT_NE(ret.find("DstBundleName"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_009 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_015
 * @tc.desc: test ToString with zero userId
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_015, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_015 begin" << std::endl;
    ContinueRecommendInfo info;
    info.userId_ = 0;
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("UserId: 0"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_015 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_016
 * @tc.desc: test ToString with empty srcBundleName and continueType
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_016, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_016 begin" << std::endl;
    ContinueRecommendInfo info;
    info.srcBundleName_ = "";
    info.continueType_ = "";
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("SrcBundleName: "), std::string::npos);
    EXPECT_NE(ret.find("ContinueType: "), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_016 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidate_ext_011
 * @tc.desc: test MarshalCandidate with hyphen and dot in fields
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidate_ext_011, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_011 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "a-b-c.d-e-f";
    candidate.dstBundleName_ = "com.domain.sub.app";
    std::string ret = info.MarshalCandidate(candidate);
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("a-b-c.d-e-f"), std::string::npos);
    EXPECT_NE(ret.find("com.domain.sub.app"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidate_ext_011 end" << std::endl;
}

/**
 * @tc.name: MarshalCandidates_ext_010
 * @tc.desc: test MarshalCandidates with single candidate
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, MarshalCandidates_ext_010, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_010 begin" << std::endl;
    ContinueRecommendInfo info;
    ContinueCandidate candidate;
    candidate.deviceId_ = "single_device";
    candidate.dstBundleName_ = "com.single.bundle";
    info.candidates_.push_back(candidate);
    std::string ret = info.MarshalCandidates();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("single_device"), std::string::npos);
    EXPECT_NE(ret.find("com.single.bundle"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest MarshalCandidates_ext_010 end" << std::endl;
}

/**
 * @tc.name: ToString_ext_017
 * @tc.desc: test ToString output contains all field labels
 * @tc.type: FUNC
 */
HWTEST_F(DmsContinueRecommendInfoExtTest, ToString_ext_017, TestSize.Level3)
{
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_017 begin" << std::endl;
    ContinueRecommendInfo info;
    info.state_ = 7;
    info.srcBundleName_ = "com.verify.labels";
    info.continueType_ = "VERIFY";
    info.userId_ = 123;
    std::string ret = info.ToString();
    EXPECT_NE(ret, "");
    EXPECT_NE(ret.find("State:"), std::string::npos);
    EXPECT_NE(ret.find("SrcBundleName:"), std::string::npos);
    EXPECT_NE(ret.find("ContinueType:"), std::string::npos);
    EXPECT_NE(ret.find("UserId:"), std::string::npos);
    EXPECT_NE(ret.find("Candidates:"), std::string::npos);
    EXPECT_NE(ret.find("State: 7"), std::string::npos);
    EXPECT_NE(ret.find("com.verify.labels"), std::string::npos);
    EXPECT_NE(ret.find("VERIFY"), std::string::npos);
    EXPECT_NE(ret.find("UserId: 123"), std::string::npos);
    DTEST_LOG << "DmsContinueRecommendInfoExtTest ToString_ext_017 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
