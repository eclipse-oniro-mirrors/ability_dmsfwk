/*
 * Copyright (c) 2022-2026 Huawei Device Co., Ltd.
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

#include "mission_info_converter_test.h"

#include <memory>

#include "mission/distributed_mission_info.h"
#include "mission/mission_constant.h"
#include "mission/mission_info_converter.h"
#include "parcel_helper.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const std::string TAG = "MissionInfoConverter";
}

void MissionInfoConverterTest::SetUpTestCase()
{
}

void MissionInfoConverterTest::TearDownTestCase()
{
}

void MissionInfoConverterTest::SetUp()
{
}

void MissionInfoConverterTest::TearDown()
{
}

/**
 * @tc.name: testConvertToDstbMissionInfos_001
 * @tc.desc: test ConvertToDstbMissionInfos when missionInfos is empty
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testConvertToDstbMissionInfos_001, TestSize.Level1)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_001 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos;
    std::vector<DstbMissionInfo> dstbMissionInfos;
    int32_t result = MissionInfoConverter::ConvertToDstbMissionInfos(missionInfos, dstbMissionInfos);
    EXPECT_EQ(ERR_OK, result);
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_001 end" << std::endl;
}

/**
 * @tc.name: testConvertToDstbMissionInfos_002
 * @tc.desc: test ConvertToDstbMissionInfos when missionInfos is not empty
 * @tc.type: FUNC
 * @tc.require: I621C1
 */
HWTEST_F(MissionInfoConverterTest, testConvertToDstbMissionInfos_002, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_002 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos;
    std::vector<DstbMissionInfo> dstbMissionInfos;
    AAFwk::MissionInfo missionInfo;
    missionInfo.want = AAFwk::Want();
    missionInfos.emplace_back(missionInfo);
    int32_t result = MissionInfoConverter::ConvertToDstbMissionInfos(missionInfos, dstbMissionInfos);
    EXPECT_EQ(ERR_OK, result);
    EXPECT_FALSE(dstbMissionInfos.empty());
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_002 end" << std::endl;
}

/**
 * @tc.name: testConvertToMissionInfos_001
 * @tc.desc: test ConvertToMissionInfos when missionInfos is empty
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testConvertToMissionInfos_001, TestSize.Level1)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_001 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos;
    std::vector<DstbMissionInfo> dstbMissionInfos;
    int32_t result = MissionInfoConverter::ConvertToMissionInfos(dstbMissionInfos, missionInfos);
    EXPECT_EQ(ERR_OK, result);
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_001 end" << std::endl;
}

/**
 * @tc.name: testConvertToMissionInfos_002
 * @tc.desc: test ConvertToMissionInfos when missionInfos is not empty
 * @tc.type: FUNC
 * @tc.require: I621C1
 */
HWTEST_F(MissionInfoConverterTest, testConvertToMissionInfos_002, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_002 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos;
    std::vector<DstbMissionInfo> dstbMissionInfos;
    DstbMissionInfo dstbMissionInfo;
    std::shared_ptr<AAFwk::Want> spWant = std::make_shared<AAFwk::Want>();
    dstbMissionInfo.baseWant = spWant;
    dstbMissionInfos.emplace_back(dstbMissionInfo);
    int32_t result = MissionInfoConverter::ConvertToMissionInfos(dstbMissionInfos, missionInfos);
    EXPECT_EQ(ERR_OK, result);
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_002 end" << std::endl;
}

/**
 * @tc.name: testWriteMissionInfosToParcel_001
 * @tc.desc: test WriteMissionInfosToParcel when missionInfos is empty
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testWriteMissionInfosToParcel_001, TestSize.Level1)
{
    DTEST_LOG << "MissionInfoConverterTest testWriteMissionInfosToParcel_001 begin" << std::endl;
    Parcel parcel;
    std::vector<AAFwk::MissionInfo> missionInfos;
    /**
     * @tc.steps: step1. test WriteMissionInfosToParcel when missionInfos.size is 0;
     */
    bool result = MissionInfoConverter::WriteMissionInfosToParcel(parcel, missionInfos);
    EXPECT_TRUE(result);
    /**
     * @tc.steps: step2. test ReadMissionInfosFromParcel when empty is not VALUE_OBJECT;
     */
    result = MissionInfoConverter::ReadMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_TRUE(result);
    /**
     * @tc.steps: step3. test WriteMissionInfosToParcel when missionInfos is not empty;
     */
    AAFwk::MissionInfo missionInfo;
    missionInfos.emplace_back(missionInfo);
    result = MissionInfoConverter::WriteMissionInfosToParcel(parcel, missionInfos);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: ReadMissionInfosFromParcel_001
 * @tc.desc: test ReadMissionInfosFromParcel when missionInfos is empty
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, ReadMissionInfosFromParcel_001, TestSize.Level1)
{
    DTEST_LOG << "MissionInfoConverterTest ReadMissionInfosFromParcel_001 begin" << std::endl;
    MessageParcel parcel;
    std::vector<AAFwk::MissionInfo> missionInfos;
    /**
     * @tc.steps: step1. test ReadMissionInfosFromParcel when len is less than 0;
     */
    PARCEL_WRITE_HELPER_NORET(parcel, Int32, 1);
    PARCEL_WRITE_HELPER_NORET(parcel, Int32, -1);
    bool result = MissionInfoConverter::ReadMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_FALSE(result);
    EXPECT_TRUE(missionInfos.empty());
    /**
     * @tc.steps: step2. test ReadMissionInfosFromParcel when len = parcel.GetReadableBytes() + 1;
     */
    PARCEL_WRITE_HELPER_NORET(parcel, Int32, 1);
    PARCEL_WRITE_HELPER_NORET(parcel, Int32, parcel.GetReadableBytes() + 1);
    result = MissionInfoConverter::ReadMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_FALSE(result);
    EXPECT_TRUE(missionInfos.empty());
    /**
     * @tc.steps: step3. test ReadMissionInfosFromParcel when len = GET_MAX_MISSIONS + 1;
     */
    PARCEL_WRITE_HELPER_NORET(parcel, Int32, 1);
    PARCEL_WRITE_HELPER_NORET(parcel, Int32, Constants::Mission::GET_MAX_MISSIONS + 1);
    result = MissionInfoConverter::ReadMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_FALSE(result);
    EXPECT_TRUE(missionInfos.empty());
    /**
     * @tc.steps: step4. test ReadMissionInfosFromParcel when len = GET_MAX_MISSIONS - 1;
     */
    PARCEL_WRITE_HELPER_NORET(parcel, Int32, 1);
    PARCEL_WRITE_HELPER_NORET(parcel, Int32, Constants::Mission::GET_MAX_MISSIONS - 1);
    result = MissionInfoConverter::ReadMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_FALSE(result);
    EXPECT_TRUE(missionInfos.empty());
    /**
     * @tc.steps: step5. test ReadMissionInfosFromParcel when missionInfo is not nullptr;
     */
    AAFwk::MissionInfo missionInfo;
    PARCEL_WRITE_HELPER_NORET(parcel, Int32, 1);
    PARCEL_WRITE_HELPER_NORET(parcel, Int32, 1);
    PARCEL_WRITE_HELPER_NORET(parcel, Parcelable, &missionInfo);
    result = MissionInfoConverter::ReadMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_TRUE(result);
    EXPECT_FALSE(missionInfos.empty());
    DTEST_LOG << "MissionInfoConverterTest ReadMissionInfosFromParcel_001 end" << std::endl;
}
namespace {
constexpr int32_t TEST_MISSION_ID = 100;
constexpr int32_t TEST_SECOND_MISSION_ID = 101;
constexpr int32_t TEST_THIRD_MISSION_ID = 102;
constexpr int32_t TEST_RUNNING_STATE = 1;
constexpr int32_t TEST_VALUE_OBJECT = 1;
constexpr int32_t TEST_VALUE_NULL = -1;
const std::string TEST_LABEL = "testLabel";
const std::string TEST_ICON_PATH = "/data/test/icon.png";
const std::string TEST_BUNDLE_NAME = "com.example.test";
const std::string TEST_ABILITY_NAME = "TestAbility";
const std::string TEST_MODULE_NAME = "testModule";

AAFwk::MissionInfo CreateMissionInfo(int32_t missionId)
{
    AAFwk::MissionInfo missionInfo;
    missionInfo.id = missionId;
    missionInfo.runningState = TEST_RUNNING_STATE;
    missionInfo.lockedState = true;
    missionInfo.label = TEST_LABEL;
    missionInfo.iconPath = TEST_ICON_PATH;
    missionInfo.continuable = true;
    missionInfo.want.SetElementName("", TEST_BUNDLE_NAME, TEST_ABILITY_NAME, TEST_MODULE_NAME);
    return missionInfo;
}

DstbMissionInfo CreateDstbMissionInfo(int32_t missionId)
{
    DstbMissionInfo missionInfo;
    missionInfo.id = missionId;
    missionInfo.runingState = TEST_RUNNING_STATE;
    missionInfo.lockedState = true;
    missionInfo.label = TEST_LABEL;
    missionInfo.iconPath = TEST_ICON_PATH;
    missionInfo.continuable = 1;
    missionInfo.baseWant = std::make_shared<AAFwk::Want>();
    missionInfo.baseWant->SetElementName("", TEST_BUNDLE_NAME, TEST_ABILITY_NAME, TEST_MODULE_NAME);
    return missionInfo;
}
} // namespace

/**
 * @tc.name: testConvertToDstbMissionInfos_003
 * @tc.desc: test ConvertToDstbMissionInfos with one mission info
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testConvertToDstbMissionInfos_003, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_003 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos = { CreateMissionInfo(TEST_MISSION_ID) };
    std::vector<DstbMissionInfo> dstbMissionInfos;
    ASSERT_EQ(MissionInfoConverter::ConvertToDstbMissionInfos(missionInfos, dstbMissionInfos), ERR_OK);
    ASSERT_EQ(dstbMissionInfos.size(), 1u);
    EXPECT_EQ(dstbMissionInfos[0].id, TEST_MISSION_ID);
    EXPECT_EQ(dstbMissionInfos[0].runingState, TEST_RUNNING_STATE);
    EXPECT_TRUE(dstbMissionInfos[0].lockedState);
    EXPECT_EQ(dstbMissionInfos[0].label, TEST_LABEL);
    EXPECT_EQ(dstbMissionInfos[0].iconPath, TEST_ICON_PATH);
    EXPECT_EQ(dstbMissionInfos[0].continuable, 1);
    EXPECT_TRUE(dstbMissionInfos[0].baseWant != nullptr);
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_003 end" << std::endl;
}

/**
 * @tc.name: testConvertToDstbMissionInfos_004
 * @tc.desc: test ConvertToDstbMissionInfos keeps the mission order
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testConvertToDstbMissionInfos_004, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_004 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos = {
        CreateMissionInfo(TEST_SECOND_MISSION_ID), CreateMissionInfo(TEST_MISSION_ID)
    };
    std::vector<DstbMissionInfo> dstbMissionInfos;
    ASSERT_EQ(MissionInfoConverter::ConvertToDstbMissionInfos(missionInfos, dstbMissionInfos), ERR_OK);
    ASSERT_EQ(dstbMissionInfos.size(), 2u);
    EXPECT_EQ(dstbMissionInfos[0].id, TEST_SECOND_MISSION_ID);
    EXPECT_EQ(dstbMissionInfos[1].id, TEST_MISSION_ID);
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_004 end" << std::endl;
}

/**
 * @tc.name: testConvertToMissionInfos_003
 * @tc.desc: test ConvertToMissionInfos with one dstb mission info
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testConvertToMissionInfos_003, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_003 begin" << std::endl;
    std::vector<DstbMissionInfo> dstbMissionInfos = { CreateDstbMissionInfo(TEST_MISSION_ID) };
    std::vector<AAFwk::MissionInfo> missionInfos;
    ASSERT_EQ(MissionInfoConverter::ConvertToMissionInfos(dstbMissionInfos, missionInfos), ERR_OK);
    ASSERT_EQ(missionInfos.size(), 1u);
    EXPECT_EQ(missionInfos[0].id, TEST_MISSION_ID);
    EXPECT_EQ(missionInfos[0].runningState, TEST_RUNNING_STATE);
    EXPECT_TRUE(missionInfos[0].lockedState);
    EXPECT_EQ(missionInfos[0].label, TEST_LABEL);
    EXPECT_EQ(missionInfos[0].iconPath, TEST_ICON_PATH);
    EXPECT_TRUE(missionInfos[0].continuable);
    EXPECT_EQ(missionInfos[0].want.GetElement().GetBundleName(), TEST_BUNDLE_NAME);
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_003 end" << std::endl;
}

/**
 * @tc.name: testConvertToMissionInfos_004
 * @tc.desc: test ConvertToMissionInfos keeps the mission order
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testConvertToMissionInfos_004, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_004 begin" << std::endl;
    std::vector<DstbMissionInfo> dstbMissionInfos = {
        CreateDstbMissionInfo(TEST_SECOND_MISSION_ID), CreateDstbMissionInfo(TEST_MISSION_ID)
    };
    std::vector<AAFwk::MissionInfo> missionInfos;
    ASSERT_EQ(MissionInfoConverter::ConvertToMissionInfos(dstbMissionInfos, missionInfos), ERR_OK);
    ASSERT_EQ(missionInfos.size(), 2u);
    EXPECT_EQ(missionInfos[0].id, TEST_SECOND_MISSION_ID);
    EXPECT_EQ(missionInfos[1].id, TEST_MISSION_ID);
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_004 end" << std::endl;
}

/**
 * @tc.name: testWriteMissionInfosToParcel_002
 * @tc.desc: test WriteMissionInfosToParcel writes the null flag for an empty vector
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testWriteMissionInfosToParcel_002, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testWriteMissionInfosToParcel_002 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos;
    Parcel parcel;
    ASSERT_TRUE(MissionInfoConverter::WriteMissionInfosToParcel(parcel, missionInfos));
    EXPECT_EQ(parcel.ReadInt32(), TEST_VALUE_NULL);
    DTEST_LOG << "MissionInfoConverterTest testWriteMissionInfosToParcel_002 end" << std::endl;
}

/**
 * @tc.name: testWriteMissionInfosToParcel_003
 * @tc.desc: test WriteMissionInfosToParcel writes the object flag and the size
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testWriteMissionInfosToParcel_003, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testWriteMissionInfosToParcel_003 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos = { CreateMissionInfo(TEST_MISSION_ID) };
    Parcel parcel;
    ASSERT_TRUE(MissionInfoConverter::WriteMissionInfosToParcel(parcel, missionInfos));
    EXPECT_EQ(parcel.ReadInt32(), TEST_VALUE_OBJECT);
    EXPECT_EQ(parcel.ReadInt32(), 1);
    DTEST_LOG << "MissionInfoConverterTest testWriteMissionInfosToParcel_003 end" << std::endl;
}

/**
 * @tc.name: testWriteMissionInfosToParcel_004
 * @tc.desc: test WriteMissionInfosToParcel writes two missions
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testWriteMissionInfosToParcel_004, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testWriteMissionInfosToParcel_004 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos = {
        CreateMissionInfo(TEST_MISSION_ID), CreateMissionInfo(TEST_SECOND_MISSION_ID)
    };
    Parcel parcel;
    ASSERT_TRUE(MissionInfoConverter::WriteMissionInfosToParcel(parcel, missionInfos));
    EXPECT_EQ(parcel.ReadInt32(), TEST_VALUE_OBJECT);
    EXPECT_EQ(parcel.ReadInt32(), 2);
    DTEST_LOG << "MissionInfoConverterTest testWriteMissionInfosToParcel_004 end" << std::endl;
}

/**
 * @tc.name: ReadMissionInfosFromParcel_002
 * @tc.desc: test ReadMissionInfosFromParcel clears the output vector for an empty mission list
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, ReadMissionInfosFromParcel_002, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest ReadMissionInfosFromParcel_002 begin" << std::endl;
    Parcel parcel;
    parcel.WriteInt32(TEST_VALUE_OBJECT);
    parcel.WriteInt32(0);
    std::vector<AAFwk::MissionInfo> missionInfos = { CreateMissionInfo(TEST_MISSION_ID) };
    ASSERT_TRUE(MissionInfoConverter::ReadMissionInfosFromParcel(parcel, missionInfos));
    EXPECT_TRUE(missionInfos.empty());
    DTEST_LOG << "MissionInfoConverterTest ReadMissionInfosFromParcel_002 end" << std::endl;
}

/**
 * @tc.name: ReadMissionInfosFromParcel_003
 * @tc.desc: test ReadMissionInfosFromParcel with a size over the maximum
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, ReadMissionInfosFromParcel_003, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest ReadMissionInfosFromParcel_003 begin" << std::endl;
    Parcel parcel;
    parcel.WriteInt32(TEST_VALUE_OBJECT);
    parcel.WriteInt32(Constants::Mission::GET_MAX_MISSIONS + 1);
    std::vector<AAFwk::MissionInfo> missionInfos;
    EXPECT_FALSE(MissionInfoConverter::ReadMissionInfosFromParcel(parcel, missionInfos));
    DTEST_LOG << "MissionInfoConverterTest ReadMissionInfosFromParcel_003 end" << std::endl;
}

/**
 * @tc.name: ReadMissionInfosFromParcel_004
 * @tc.desc: test ReadMissionInfosFromParcel with a missing mission payload
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, ReadMissionInfosFromParcel_004, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest ReadMissionInfosFromParcel_004 begin" << std::endl;
    Parcel parcel;
    parcel.WriteInt32(TEST_VALUE_OBJECT);
    parcel.WriteInt32(1);
    std::vector<AAFwk::MissionInfo> missionInfos;
    EXPECT_FALSE(MissionInfoConverter::ReadMissionInfosFromParcel(parcel, missionInfos));
    DTEST_LOG << "MissionInfoConverterTest ReadMissionInfosFromParcel_004 end" << std::endl;
}

/**
 * @tc.name: ReadMissionInfosFromParcel_005
 * @tc.desc: test WriteMissionInfosToParcel and ReadMissionInfosFromParcel round trip
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, ReadMissionInfosFromParcel_005, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest ReadMissionInfosFromParcel_005 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos = {
        CreateMissionInfo(TEST_MISSION_ID), CreateMissionInfo(TEST_SECOND_MISSION_ID)
    };
    Parcel parcel;
    ASSERT_TRUE(MissionInfoConverter::WriteMissionInfosToParcel(parcel, missionInfos));
    std::vector<AAFwk::MissionInfo> readInfos;
    ASSERT_TRUE(MissionInfoConverter::ReadMissionInfosFromParcel(parcel, readInfos));
    ASSERT_EQ(readInfos.size(), 2u);
    EXPECT_EQ(readInfos[0].id, TEST_MISSION_ID);
    EXPECT_EQ(readInfos[1].label, TEST_LABEL);
    DTEST_LOG << "MissionInfoConverterTest ReadMissionInfosFromParcel_005 end" << std::endl;
}
/**
 * @tc.name: testConvertToDstbMissionInfos_005
 * @tc.desc: test ConvertToDstbMissionInfos maps the false continuable flag
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testConvertToDstbMissionInfos_005, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_005 begin" << std::endl;
    AAFwk::MissionInfo missionInfo = CreateMissionInfo(TEST_MISSION_ID);
    missionInfo.continuable = false;
    std::vector<AAFwk::MissionInfo> missionInfos = { missionInfo };
    std::vector<DstbMissionInfo> dstbMissionInfos;
    ASSERT_EQ(MissionInfoConverter::ConvertToDstbMissionInfos(missionInfos, dstbMissionInfos), ERR_OK);
    ASSERT_EQ(dstbMissionInfos.size(), 1u);
    EXPECT_EQ(dstbMissionInfos[0].continuable, 0);
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_005 end" << std::endl;
}

/**
 * @tc.name: testConvertToMissionInfos_005
 * @tc.desc: test ConvertToMissionInfos maps the false continuable flag
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testConvertToMissionInfos_005, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_005 begin" << std::endl;
    DstbMissionInfo dstbMissionInfo = CreateDstbMissionInfo(TEST_MISSION_ID);
    dstbMissionInfo.continuable = 0;
    std::vector<DstbMissionInfo> dstbMissionInfos = { dstbMissionInfo };
    std::vector<AAFwk::MissionInfo> missionInfos;
    ASSERT_EQ(MissionInfoConverter::ConvertToMissionInfos(dstbMissionInfos, missionInfos), ERR_OK);
    ASSERT_EQ(missionInfos.size(), 1u);
    EXPECT_FALSE(missionInfos[0].continuable);
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_005 end" << std::endl;
}

/**
 * @tc.name: testConvertToDstbMissionInfos_006
 * @tc.desc: test ConvertToDstbMissionInfos keeps the order and the want of several missions
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testConvertToDstbMissionInfos_006, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_006 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos = {
        CreateMissionInfo(TEST_MISSION_ID), CreateMissionInfo(TEST_SECOND_MISSION_ID),
        CreateMissionInfo(TEST_THIRD_MISSION_ID)
    };
    std::vector<DstbMissionInfo> dstbMissionInfos;
    ASSERT_EQ(MissionInfoConverter::ConvertToDstbMissionInfos(missionInfos, dstbMissionInfos), ERR_OK);
    ASSERT_EQ(dstbMissionInfos.size(), 3u);
    EXPECT_EQ(dstbMissionInfos[0].id, TEST_MISSION_ID);
    EXPECT_EQ(dstbMissionInfos[1].id, TEST_SECOND_MISSION_ID);
    EXPECT_EQ(dstbMissionInfos[2].id, TEST_THIRD_MISSION_ID);
    ASSERT_NE(dstbMissionInfos[2].baseWant, nullptr);
    EXPECT_EQ(dstbMissionInfos[2].baseWant->GetElement().GetBundleName(), TEST_BUNDLE_NAME);
    EXPECT_EQ(dstbMissionInfos[2].baseWant->GetElement().GetAbilityName(), TEST_ABILITY_NAME);
    EXPECT_EQ(dstbMissionInfos[2].runingState, TEST_RUNNING_STATE);
    EXPECT_EQ(dstbMissionInfos[2].continuable, 1);
    DTEST_LOG << "MissionInfoConverterTest testConvertToDstbMissionInfos_006 end" << std::endl;
}

/**
 * @tc.name: testConvertToMissionInfos_006
 * @tc.desc: test ConvertToMissionInfos keeps empty label and icon path
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testConvertToMissionInfos_006, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_006 begin" << std::endl;
    DstbMissionInfo dstbMissionInfo = CreateDstbMissionInfo(TEST_MISSION_ID);
    dstbMissionInfo.label.clear();
    dstbMissionInfo.iconPath.clear();
    std::vector<DstbMissionInfo> dstbMissionInfos = { dstbMissionInfo };
    std::vector<AAFwk::MissionInfo> missionInfos;
    ASSERT_EQ(MissionInfoConverter::ConvertToMissionInfos(dstbMissionInfos, missionInfos), ERR_OK);
    ASSERT_EQ(missionInfos.size(), 1u);
    EXPECT_TRUE(missionInfos[0].label.empty());
    EXPECT_TRUE(missionInfos[0].iconPath.empty());
    EXPECT_EQ(missionInfos[0].want.GetElement().GetBundleName(), TEST_BUNDLE_NAME);
    EXPECT_TRUE(missionInfos[0].lockedState);
    DTEST_LOG << "MissionInfoConverterTest testConvertToMissionInfos_006 end" << std::endl;
}

/**
 * @tc.name: testWriteMissionInfosToParcel_005
 * @tc.desc: test WriteMissionInfosToParcel writes the null flag for an empty list
 * @tc.type: FUNC
 */
HWTEST_F(MissionInfoConverterTest, testWriteMissionInfosToParcel_005, TestSize.Level3)
{
    DTEST_LOG << "MissionInfoConverterTest testWriteMissionInfosToParcel_005 begin" << std::endl;
    std::vector<AAFwk::MissionInfo> missionInfos;
    Parcel parcel;
    ASSERT_TRUE(MissionInfoConverter::WriteMissionInfosToParcel(parcel, missionInfos));
    EXPECT_EQ(parcel.ReadInt32(), TEST_VALUE_NULL);
    std::vector<AAFwk::MissionInfo> readInfos = { CreateMissionInfo(TEST_MISSION_ID) };
    ASSERT_TRUE(MissionInfoConverter::ReadMissionInfosFromParcel(parcel, readInfos));
    ASSERT_EQ(readInfos.size(), 1u);
    EXPECT_EQ(readInfos[0].id, TEST_MISSION_ID);
    DTEST_LOG << "MissionInfoConverterTest testWriteMissionInfosToParcel_005 end" << std::endl;
}
} // DistributedSchedule
} // namespace OHOS