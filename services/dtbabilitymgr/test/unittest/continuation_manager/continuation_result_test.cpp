/**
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

#include "continuation_result_test.h"

#include "message_parcel.h"
#include "parcel.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const std::string MOCK_DEVICE_ID = "deviceId123";
const std::string MOCK_DEVICE_TYPE = "tablet";
const std::string MOCK_DEVICE_NAME = "MyTablet";
const std::string TEST_DEVICE_ID1 = "test deviceId1";
const std::string TEST_DEVICE_ID2 = "test deviceId2";
const std::string TEST_DEVICE_TYPE1 = "test deviceType1";
const std::string TEST_DEVICE_TYPE2 = "test deviceType2";
const std::string TEST_DEVICE_NAME1 = "test deviceName1";
const std::string TEST_DEVICE_NAME2 = "test deviceName2";
const std::string EMPTY_STRING = "";
constexpr int32_t VALUE_NULL = -1;
constexpr int32_t VALUE_OBJECT = 1;
constexpr int32_t INVALID_LEN = -1;
}

void ContinuationResultTest::SetUpTestCase()
{
    DTEST_LOG << "ContinuationResultTest::SetUpTestCase" << std::endl;
}

void ContinuationResultTest::TearDownTestCase()
{
    DTEST_LOG << "ContinuationResultTest::TearDownTestCase" << std::endl;
}

void ContinuationResultTest::SetUp()
{
    DTEST_LOG << "ContinuationResultTest::SetUp" << std::endl;
}

void ContinuationResultTest::TearDown()
{
    DTEST_LOG << "ContinuationResultTest::TearDown" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_001
 * @tc.desc: default construct and getters return empty
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_001, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest_001 begin" << std::endl;
    ContinuationResult result;
    EXPECT_EQ(result.GetDeviceId(), "");
    EXPECT_EQ(result.GetDeviceType(), "");
    EXPECT_EQ(result.GetDeviceName(), "");
    DTEST_LOG << "ContinuationResultTest_001 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_002
 * @tc.desc: setters/getters round trip
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_002, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest_002 begin" << std::endl;
    ContinuationResult result;
    result.SetDeviceId(MOCK_DEVICE_ID);
    result.SetDeviceType(MOCK_DEVICE_TYPE);
    result.SetDeviceName(MOCK_DEVICE_NAME);
    EXPECT_EQ(result.GetDeviceId(), MOCK_DEVICE_ID);
    EXPECT_EQ(result.GetDeviceType(), MOCK_DEVICE_TYPE);
    EXPECT_EQ(result.GetDeviceName(), MOCK_DEVICE_NAME);
    DTEST_LOG << "ContinuationResultTest_002 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_003
 * @tc.desc: Marshalling then Unmarshalling preserves values
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_003, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest_003 begin" << std::endl;
    ContinuationResult result;
    result.SetDeviceId(MOCK_DEVICE_ID);
    result.SetDeviceType(MOCK_DEVICE_TYPE);
    result.SetDeviceName(MOCK_DEVICE_NAME);

    MessageParcel parcel;
    EXPECT_TRUE(result.Marshalling(parcel));
    ContinuationResult* restored = ContinuationResult::Unmarshalling(parcel);
    ASSERT_NE(restored, nullptr);
    EXPECT_EQ(restored->GetDeviceId(), MOCK_DEVICE_ID);
    EXPECT_EQ(restored->GetDeviceType(), MOCK_DEVICE_TYPE);
    EXPECT_EQ(restored->GetDeviceName(), MOCK_DEVICE_NAME);
    delete restored;
    DTEST_LOG << "ContinuationResultTest_003 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_004
 * @tc.desc: WriteContinuationResultsToParcel with empty vector writes VALUE_NULL
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_004, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest_004 begin" << std::endl;
    MessageParcel parcel;
    std::vector<ContinuationResult> results;
    EXPECT_TRUE(ContinuationResult::WriteContinuationResultsToParcel(parcel, results));
    std::vector<ContinuationResult> readResults;
    EXPECT_TRUE(ContinuationResult::ReadContinuationResultsFromParcel(parcel, readResults));
    EXPECT_TRUE(readResults.empty());
    DTEST_LOG << "ContinuationResultTest_004 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_005
 * @tc.desc: Write/Read a vector of multiple ContinuationResults
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_005, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest_005 begin" << std::endl;
    std::vector<ContinuationResult> results;
    ContinuationResult r1;
    r1.SetDeviceId("dev1");
    r1.SetDeviceType("phone");
    r1.SetDeviceName("Phone1");
    results.push_back(r1);
    ContinuationResult r2;
    r2.SetDeviceId("dev2");
    r2.SetDeviceType("tablet");
    r2.SetDeviceName("Tablet2");
    results.push_back(r2);

    MessageParcel parcel;
    EXPECT_TRUE(ContinuationResult::WriteContinuationResultsToParcel(parcel, results));
    std::vector<ContinuationResult> readResults;
    EXPECT_TRUE(ContinuationResult::ReadContinuationResultsFromParcel(parcel, readResults));
    EXPECT_EQ(readResults.size(), results.size());
    EXPECT_EQ(readResults[0].GetDeviceId(), "dev1");
    EXPECT_EQ(readResults[1].GetDeviceName(), "Tablet2");
    DTEST_LOG << "ContinuationResultTest_005 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_006
 * @tc.desc: test default-constructed object has empty values
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_006, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_006 begin" << std::endl;
    ContinuationResult continuationResult;
    EXPECT_EQ(EMPTY_STRING, continuationResult.GetDeviceId());
    EXPECT_EQ(EMPTY_STRING, continuationResult.GetDeviceType());
    EXPECT_EQ(EMPTY_STRING, continuationResult.GetDeviceName());
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_006 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_007
 * @tc.desc: test Marshalling and ReadFromParcel round-trip
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_007, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_007 begin" << std::endl;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(TEST_DEVICE_ID1);
    continuationResult.SetDeviceType(TEST_DEVICE_TYPE1);
    continuationResult.SetDeviceName(TEST_DEVICE_NAME1);
    Parcel parcel;
    bool result1 = continuationResult.Marshalling(parcel);
    ASSERT_NE(false, result1);
    bool result2 = continuationResult.ReadFromParcel(parcel);
    ASSERT_NE(false, result2);
    EXPECT_EQ(true, result1);
    EXPECT_EQ(true, result2);
    EXPECT_EQ(TEST_DEVICE_ID1, continuationResult.GetDeviceId());
    EXPECT_EQ(TEST_DEVICE_TYPE1, continuationResult.GetDeviceType());
    EXPECT_EQ(TEST_DEVICE_NAME1, continuationResult.GetDeviceName());
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_007 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_008
 * @tc.desc: test Marshalling and Unmarshalling round-trip
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_008, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_008 begin" << std::endl;
    ContinuationResult continuationResult1;
    continuationResult1.SetDeviceId(TEST_DEVICE_ID1);
    continuationResult1.SetDeviceType(TEST_DEVICE_TYPE1);
    continuationResult1.SetDeviceName(TEST_DEVICE_NAME1);
    Parcel parcel;
    bool result1 = continuationResult1.Marshalling(parcel);
    ASSERT_NE(false, result1);
    sptr<ContinuationResult> continuationResult2 = continuationResult1.Unmarshalling(parcel);
    ASSERT_NE(nullptr, continuationResult2);
    EXPECT_EQ(true, result1);
    EXPECT_EQ(TEST_DEVICE_ID1, continuationResult2->GetDeviceId());
    EXPECT_EQ(TEST_DEVICE_TYPE1, continuationResult2->GetDeviceType());
    EXPECT_EQ(TEST_DEVICE_NAME1, continuationResult2->GetDeviceName());
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_008 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_009
 * @tc.desc: test Marshalling with default-constructed object
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_009, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_009 begin" << std::endl;
    ContinuationResult continuationResult;
    Parcel parcel;
    bool result = continuationResult.Marshalling(parcel);
    EXPECT_EQ(true, result);
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_009 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_010
 * @tc.desc: test WriteContinuationResultsToParcel and ReadContinuationResultsFromParcel with multiple results
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_010, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_010 begin" << std::endl;
    std::vector<ContinuationResult> continuationResults1;
    ContinuationResult continuationResult1;
    continuationResult1.SetDeviceId(TEST_DEVICE_ID1);
    continuationResult1.SetDeviceType(TEST_DEVICE_TYPE1);
    continuationResult1.SetDeviceName(TEST_DEVICE_NAME1);
    ContinuationResult continuationResult2;
    continuationResult2.SetDeviceId(TEST_DEVICE_ID2);
    continuationResult2.SetDeviceType(TEST_DEVICE_TYPE2);
    continuationResult2.SetDeviceName(TEST_DEVICE_NAME2);
    continuationResults1.emplace_back(continuationResult1);
    continuationResults1.emplace_back(continuationResult2);
    Parcel parcel;
    std::vector<ContinuationResult> continuationResults2;
    bool result1 = ContinuationResult::WriteContinuationResultsToParcel(parcel, continuationResults1);
    ASSERT_NE(false, result1);
    bool result2 = ContinuationResult::ReadContinuationResultsFromParcel(parcel, continuationResults2);
    ASSERT_NE(false, result2);
    EXPECT_EQ(true, result1);
    EXPECT_EQ(true, result2);
    EXPECT_EQ(continuationResults1.size(), continuationResults2.size());
    for (size_t i = 0; i < continuationResults1.size(); ++i) {
        EXPECT_EQ(continuationResults1[i].GetDeviceId(), continuationResults2[i].GetDeviceId());
        EXPECT_EQ(continuationResults1[i].GetDeviceType(), continuationResults2[i].GetDeviceType());
        EXPECT_EQ(continuationResults1[i].GetDeviceName(), continuationResults2[i].GetDeviceName());
    }
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_010 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_011
 * @tc.desc: test WriteContinuationResultsToParcel with empty vector
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_011, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_011 begin" << std::endl;
    Parcel parcel;
    std::vector<ContinuationResult> continuationResults;
    bool result = ContinuationResult::WriteContinuationResultsToParcel(parcel, continuationResults);
    EXPECT_TRUE(result);
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_011 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_012
 * @tc.desc: test WriteContinuationResultsToParcel with single element
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_012, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_012 begin" << std::endl;
    std::vector<ContinuationResult> continuationResults1;
    ContinuationResult continuationResult1;
    continuationResult1.SetDeviceId(TEST_DEVICE_ID1);
    continuationResult1.SetDeviceType(TEST_DEVICE_TYPE1);
    continuationResult1.SetDeviceName(TEST_DEVICE_NAME1);
    continuationResults1.emplace_back(continuationResult1);
    Parcel parcel;
    std::vector<ContinuationResult> continuationResults2;
    bool result1 = ContinuationResult::WriteContinuationResultsToParcel(parcel, continuationResults1);
    ASSERT_NE(false, result1);
    bool result2 = ContinuationResult::ReadContinuationResultsFromParcel(parcel, continuationResults2);
    ASSERT_NE(false, result2);
    EXPECT_EQ(true, result1);
    EXPECT_EQ(true, result2);
    EXPECT_EQ(1u, continuationResults2.size());
    EXPECT_EQ(TEST_DEVICE_ID1, continuationResults2[0].GetDeviceId());
    EXPECT_EQ(TEST_DEVICE_TYPE1, continuationResults2[0].GetDeviceType());
    EXPECT_EQ(TEST_DEVICE_NAME1, continuationResults2[0].GetDeviceName());
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_012 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_013
 * @tc.desc: test ReadContinuationResultsFromParcel when VALUE_NULL is written
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_013, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_013 begin" << std::endl;
    Parcel parcel;
    std::vector<ContinuationResult> continuationResults;
    parcel.WriteInt32(VALUE_NULL);
    bool result = ContinuationResult::ReadContinuationResultsFromParcel(parcel, continuationResults);
    EXPECT_TRUE(result);
    EXPECT_EQ(0u, continuationResults.size());
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_013 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_014
 * @tc.desc: test ReadContinuationResultsFromParcel when len is less than 0
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_014, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_014 begin" << std::endl;
    Parcel parcel;
    std::vector<ContinuationResult> continuationResults;
    parcel.WriteInt32(VALUE_OBJECT);
    parcel.WriteInt32(INVALID_LEN);
    bool result = ContinuationResult::ReadContinuationResultsFromParcel(parcel, continuationResults);
    EXPECT_FALSE(result);
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_014 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_015
 * @tc.desc: test ReadContinuationResultsFromParcel when size exceeds readable bytes
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_015, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_015 begin" << std::endl;
    Parcel parcel;
    std::vector<ContinuationResult> continuationResults;
    parcel.WriteInt32(VALUE_OBJECT);
    parcel.WriteInt32(parcel.GetReadableBytes() + 1);
    bool result = ContinuationResult::ReadContinuationResultsFromParcel(parcel, continuationResults);
    EXPECT_FALSE(result);
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_015 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_016
 * @tc.desc: test ReadContinuationResultsFromParcel when size exceeds max_size
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_016, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_016 begin" << std::endl;
    Parcel parcel;
    std::vector<ContinuationResult> continuationResults;
    parcel.WriteInt32(VALUE_OBJECT);
    parcel.WriteInt32(continuationResults.max_size() + 1);
    bool result = ContinuationResult::ReadContinuationResultsFromParcel(parcel, continuationResults);
    EXPECT_FALSE(result);
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_016 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_017
 * @tc.desc: test ReadContinuationResultsFromParcel when continuationResult is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_017, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_017 begin" << std::endl;
    Parcel parcel;
    ContinuationResult* continuationResult = nullptr;
    std::vector<ContinuationResult> continuationResults;
    parcel.WriteInt32(VALUE_OBJECT);
    parcel.WriteInt32(1);
    parcel.WriteParcelable(continuationResult);
    bool result = ContinuationResult::ReadContinuationResultsFromParcel(parcel, continuationResults);
    EXPECT_FALSE(result);
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_017 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_018
 * @tc.desc: test ReadContinuationResultsFromParcel when size equals readable bytes (edge case)
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_018, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_018 begin" << std::endl;
    Parcel parcel;
    std::vector<ContinuationResult> continuationResults;
    parcel.WriteInt32(VALUE_OBJECT);
    parcel.WriteInt32(parcel.GetReadableBytes());
    bool result = ContinuationResult::ReadContinuationResultsFromParcel(parcel, continuationResults);
    EXPECT_FALSE(result);
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_018 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_019
 * @tc.desc: test ReadContinuationResultsFromParcel when size is max_size - 1 (edge case)
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_019, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_019 begin" << std::endl;
    Parcel parcel;
    std::vector<ContinuationResult> continuationResults;
    parcel.WriteInt32(VALUE_OBJECT);
    parcel.WriteInt32(continuationResults.max_size() - 1);
    bool result = ContinuationResult::ReadContinuationResultsFromParcel(parcel, continuationResults);
    EXPECT_FALSE(result);
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_019 end" << std::endl;
}

/**
 * @tc.name: ContinuationResultTest_020
 * @tc.desc: test overwrite setters - set values twice and verify latest
 * @tc.type: FUNC
 */
HWTEST_F(ContinuationResultTest, ContinuationResultTest_020, TestSize.Level3)
{
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_020 begin" << std::endl;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(TEST_DEVICE_ID1);
    continuationResult.SetDeviceType(TEST_DEVICE_TYPE1);
    continuationResult.SetDeviceName(TEST_DEVICE_NAME1);
    continuationResult.SetDeviceId(TEST_DEVICE_ID2);
    continuationResult.SetDeviceType(TEST_DEVICE_TYPE2);
    continuationResult.SetDeviceName(TEST_DEVICE_NAME2);
    EXPECT_EQ(TEST_DEVICE_ID2, continuationResult.GetDeviceId());
    EXPECT_EQ(TEST_DEVICE_TYPE2, continuationResult.GetDeviceType());
    EXPECT_EQ(TEST_DEVICE_NAME2, continuationResult.GetDeviceName());
    DTEST_LOG << "ContinuationResultTest ContinuationResultTest_020 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
