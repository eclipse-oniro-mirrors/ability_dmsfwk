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

#include "distributed_mission_info_test.h"
#include <memory>
#include "change_notification.h"
#define private public
#include "mission/distributed_data_change_listener.h"
#include "mission/distributed_mission_info.h"
#include "mission/mission_changed_notify.h"
#undef private
#include "mission/mission_constant.h"
#include "mock_remote_stub.h"
#include "parcel_helper.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
constexpr int32_t TEST_INVALID_VALUE = -1;
constexpr int32_t TEST_PARCEL_WRITE_VALUE = 1;
constexpr size_t TEST_PARCEL_WRITE_LEN = 5;
const std::string TEST_DEVICE_ID = "test deviceId";
const std::u16string TEST_DEVICEID = u"invalid deviceId";
const std::u16string TEST_DEVICEID_TO_RETURN_FALSE = u"deviceId to return false";

class LocalMockRemoteStub : public MockRemoteStub {
public:
    int32_t SendRequest(uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option) override
    {
        (void)data;
        (void)reply;
        (void)option;
        constexpr uint32_t CODE_NOTIFY_MISSION = 0;
        constexpr uint32_t NOTIFY_SNAP_SHOT = 1;
        constexpr uint32_t NOTIFY_NET_DISCONNECT = 2;
        constexpr int32_t FAIL_ON_NTH_NOTIFY_CALL = 2;
        if (code == CODE_NOTIFY_MISSION || code == NOTIFY_SNAP_SHOT || code == NOTIFY_NET_DISCONNECT) {
            ++notifySeq_;
            if (notifySeq_ == FAIL_ON_NTH_NOTIFY_CALL) {
                return -1;
            }
        }
        return 0;
    }

private:
    int notifySeq_ = 0;
};
}
void DistributedMissionInfoTest::SetUpTestCase()
{
}

void DistributedMissionInfoTest::TearDownTestCase()
{
}

void DistributedMissionInfoTest::SetUp()
{
}

void DistributedMissionInfoTest::TearDown()
{
}

/**
 * @tc.name: testReadFromParcel001
 * @tc.desc: test ReadFromParcel
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testReadFromParcel001, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadFromParcel001 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    bool ret = dstbMissionInfo.Marshalling(parcel);
    EXPECT_TRUE(ret);
    ret = dstbMissionInfo.ReadFromParcel(parcel);
    EXPECT_TRUE(ret);
    DTEST_LOG << "DistributedMissionInfoTest testReadFromParcel001 end" << std::endl;
}

/**
 * @tc.name: testReadFromParcel002
 * @tc.desc: test ReadFromParcel when combinedMissionIds read failed
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testReadFromParcel002, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadFromParcel002 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    for (size_t i = 0; i < TEST_PARCEL_WRITE_LEN; i++) {
        parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    }
    bool ret = dstbMissionInfo.ReadFromParcel(parcel);
    EXPECT_FALSE(ret);
    DTEST_LOG << "DistributedMissionInfoTest testReadFromParcel002 end" << std::endl;
}

/**
 * @tc.name: testUnmarshalling001
 * @tc.desc: test Unmarshalling
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testUnmarshalling001, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testUnmarshalling001 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    bool ret = dstbMissionInfo.Marshalling(parcel);
    EXPECT_TRUE(ret);
    DstbMissionInfo*  dstbMissionInfoReturn = dstbMissionInfo.Unmarshalling(parcel);
    EXPECT_NE(nullptr, dstbMissionInfoReturn);
    DTEST_LOG << "DistributedMissionInfoTest testUnmarshalling001 end" << std::endl;
}

/**
 * @tc.name: testUnmarshalling002
 * @tc.desc: test Unmarshalling when combinedMissionIds read failed
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testUnmarshalling002, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testUnmarshalling002 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    for (size_t i = 0; i < TEST_PARCEL_WRITE_LEN; i++) {
        parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    }
    DstbMissionInfo*  dstbMissionInfoReturn = dstbMissionInfo.Unmarshalling(parcel);
    EXPECT_EQ(nullptr, dstbMissionInfoReturn);
    DTEST_LOG << "DistributedMissionInfoTest testUnmarshalling002 end" << std::endl;
}

/**
 * @tc.name: testMarshalling001
 * @tc.desc: write data to parcel
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testMarshalling001, TestSize.Level3)
{
    /**
     * @tc.steps: step1. test Marshalling.
     */
    DstbMissionInfo dstbMissionInfo;
    Parcel data;
    auto ret = dstbMissionInfo.Marshalling(data);
    EXPECT_EQ(ret, true);
    /**
     * @tc.steps: step2. test OnChange when insertEntries is not empty.
     */
    std::vector<DistributedKv::Entry> insertEntries;
    std::vector<DistributedKv::Entry> updateEntries;
    std::vector<DistributedKv::Entry> deleteEntries;
    DistributedKv::Entry entry;
    entry.key = "key";
    entry.value = "value";
    insertEntries.emplace_back(entry);
    updateEntries.emplace_back(entry);
    deleteEntries.emplace_back(entry);
    std::string deviceId = "device";
    DistributedKv::ChangeNotification changeNotification(std::move(insertEntries), std::move(updateEntries),
        std::move(deleteEntries), deviceId, false);
    DistributedDataChangeListener distributedDataChangeListener;
    distributedDataChangeListener.OnChange(changeNotification);
    /**
     * @tc.steps: step3. test KeyInfo when strVector.size() == MAX_SPLIT_VARS.
     */
    insertEntries.clear();
    updateEntries.clear();
    deleteEntries.clear();
    entry.key = "key_0";
    insertEntries.emplace_back(entry);
    updateEntries.emplace_back(entry);
    deleteEntries.emplace_back(entry);
    DistributedKv::ChangeNotification changeNotification1(std::move(insertEntries), std::move(updateEntries),
        std::move(deleteEntries), deviceId, false);
    distributedDataChangeListener.OnChange(changeNotification);
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel001
 * @tc.desc: test ReadDstbMissionInfosFromParcel
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel001, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel001 start" << std::endl;
     /**
     * @tc.steps: step1. test ReadDstbMissionInfosFromParcel.
     */
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    std::vector<DstbMissionInfo> missionInfos;
    bool ret = dstbMissionInfo.ReadDstbMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_TRUE(ret);
    EXPECT_EQ(0, missionInfos.size());
    /**
     * @tc.steps: step2. test KeyInfo when StrToInt failed.
     */
    std::vector<DistributedKv::Entry> insertEntries;
    std::vector<DistributedKv::Entry> updateEntries;
    std::vector<DistributedKv::Entry> deleteEntries;
    DistributedKv::Entry entry;
    entry.key = "invalid_key";
    entry.value = "value";
    insertEntries.emplace_back(entry);
    updateEntries.emplace_back(entry);
    deleteEntries.emplace_back(entry);
    std::string deviceId = "device";
    DistributedKv::ChangeNotification changeNotification(std::move(insertEntries), std::move(updateEntries),
        std::move(deleteEntries), deviceId, false);
    DistributedDataChangeListener distributedDataChangeListener;
    distributedDataChangeListener.OnChange(changeNotification);
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel001 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel002
 * @tc.desc: test ReadDstbMissionInfosFromParcel when len < 0
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel002, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel002 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    std::vector<DstbMissionInfo> missionInfos;
    parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    parcel.WriteInt32(TEST_INVALID_VALUE);
    bool ret = dstbMissionInfo.ReadDstbMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_FALSE(ret);
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel002 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel003
 * @tc.desc: test ReadDstbMissionInfosFromParcel when size > parcel.GetReadableBytes()
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel003, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel003 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    std::vector<DstbMissionInfo> missionInfos;
    parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    parcel.WriteInt32(parcel.GetReadableBytes() + 1);
    bool ret = dstbMissionInfo.ReadDstbMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_FALSE(ret);
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel003 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel004
 * @tc.desc: test ReadDstbMissionInfosFromParcel when size > GET_MAX_MISSIONS
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel004, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel004 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    std::vector<DstbMissionInfo> missionInfos;
    parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    parcel.WriteInt32(Constants::Mission::GET_MAX_MISSIONS + 1);
    bool ret = dstbMissionInfo.ReadDstbMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_FALSE(ret);
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel004 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel005
 * @tc.desc: test ReadDstbMissionInfosFromParcel when size = GET_MAX_MISSIONS - 1
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel005, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel005 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    std::vector<DstbMissionInfo> missionInfos;
    parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    parcel.WriteInt32(Constants::Mission::GET_MAX_MISSIONS - 1);
    bool ret = dstbMissionInfo.ReadDstbMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_FALSE(ret);
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel005 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel006
 * @tc.desc: test ReadDstbMissionInfosFromParcel when ptr is nullptr
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel006, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel006 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    std::vector<DstbMissionInfo> missionInfos;
    parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    parcel.WriteParcelable(nullptr);
    bool ret = dstbMissionInfo.ReadDstbMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_FALSE(ret);
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel006 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel007
 * @tc.desc: test ReadDstbMissionInfosFromParcel when ptr is not nullptr
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel007, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel007 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    std::vector<DstbMissionInfo> missionInfos;
    parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    parcel.WriteParcelable(&dstbMissionInfo);
    bool ret = dstbMissionInfo.ReadDstbMissionInfosFromParcel(parcel, missionInfos);
    EXPECT_TRUE(ret);
    EXPECT_EQ(1, missionInfos.size());
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel007 end" << std::endl;
}

/**
 * @tc.name: testWriteDstbMissionInfosToParcel001
 * @tc.desc: test WriteDstbMissionInfosToParcel when missionInfos is empty
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testWriteDstbMissionInfosToParcel001, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testWriteDstbMissionInfosToParcel001 start" << std::endl;
    /**
     * @tc.steps: step1. test NotifyMissionsChanged when remoteObject is nullptr
     */
    sptr<IRemoteObject> remoteObject = nullptr;
    MissionChangedNotify::NotifyMissionsChanged(remoteObject, TEST_DEVICEID);
    /**
     * @tc.steps: step2. test NotifyMissionsChanged when remoteObject is not nullptr
     */
    remoteObject = new LocalMockRemoteStub();
    MissionChangedNotify::NotifyMissionsChanged(remoteObject, TEST_DEVICEID);
    /**
     * @tc.steps: step3. test NotifyMissionsChanged when remoteObject return false
     */
    MissionChangedNotify::NotifyMissionsChanged(remoteObject, TEST_DEVICEID_TO_RETURN_FALSE);
    /**
     * @tc.steps: step4. test WriteDstbMissionInfosToParcel when missionInfos is empty
     */
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    std::vector<DstbMissionInfo> missionInfos;
    bool ret = dstbMissionInfo.WriteDstbMissionInfosToParcel(parcel, missionInfos);
    EXPECT_TRUE(ret);
    DTEST_LOG << "DistributedMissionInfoTest testWriteDstbMissionInfosToParcel001 end" << std::endl;
}

/**
 * @tc.name: testWriteDstbMissionInfosToParcel002
 * @tc.desc: test WriteDstbMissionInfosToParcel
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testWriteDstbMissionInfosToParcel002, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testWriteDstbMissionInfosToParcel002 start" << std::endl;
    int32_t missionId = 0;
    /**
     * @tc.steps: step1. test NotifySnapshot when remoteObject is nullptr
     */
    sptr<IRemoteObject> remoteObject = nullptr;
    MissionChangedNotify::NotifySnapshot(remoteObject, TEST_DEVICEID, missionId);
    /**
     * @tc.steps: step2. test NotifySnapshot when remoteObject is not nullptr
     */
    remoteObject = new LocalMockRemoteStub();
    MissionChangedNotify::NotifySnapshot(remoteObject, TEST_DEVICEID, missionId);
    /**
     * @tc.steps: step3. test NotifySnapshot when remoteObject return false
     */
    MissionChangedNotify::NotifySnapshot(remoteObject, TEST_DEVICEID_TO_RETURN_FALSE, missionId);
    /**
     * @tc.steps: step4. test WriteDstbMissionInfosToParcel
     */
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    std::vector<DstbMissionInfo> missionInfos;
    missionInfos.emplace_back(dstbMissionInfo);
    bool ret = dstbMissionInfo.WriteDstbMissionInfosToParcel(parcel, missionInfos);
    EXPECT_TRUE(ret);
    DTEST_LOG << "DistributedMissionInfoTest testWriteDstbMissionInfosToParcel002 end" << std::endl;
}

/**
 * @tc.name: testToString001
 * @tc.desc: print a missionInfo
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testToString001, TestSize.Level3)
{
    int32_t state = 0;
    /**
     * @tc.steps: step1. test NotifyNetDisconnect when remoteObject is nullptr
     */
    sptr<IRemoteObject> remoteObject = nullptr;
    MissionChangedNotify::NotifyNetDisconnect(remoteObject, TEST_DEVICEID, state);
    /**
     * @tc.steps: step2. test NotifyNetDisconnect when remoteObject is not nullptr
     */
    remoteObject = new LocalMockRemoteStub();
    MissionChangedNotify::NotifyNetDisconnect(remoteObject, TEST_DEVICEID, state);
    /**
     * @tc.steps: step3. test NotifyNetDisconnect when remoteObject is not nullptr
     */
    MissionChangedNotify::NotifyNetDisconnect(remoteObject, TEST_DEVICEID_TO_RETURN_FALSE, state);
    /**
     * @tc.steps: step4. test ToString print a missionInfo.
     */
    DstbMissionInfo dstbMissionInfo;
    auto ret = dstbMissionInfo.ToString();
    EXPECT_NE(ret, "");
}

/**
 * @tc.name: testToString002
 * @tc.desc: test ToString
 * @tc.type: FUNC
 * @tc.require: I5O2P9
 */
HWTEST_F(DistributedMissionInfoTest, testToString002, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testToString002 start" << std::endl;
    /**
     * @tc.steps: step1. test ToString.
     */
    DstbMissionInfo dstbMissionInfo;
    dstbMissionInfo.baseWant = std::make_shared<AAFwk::Want>();
    dstbMissionInfo.topAbility = std::make_shared<AppExecFwk::ElementName>();
    dstbMissionInfo.baseAbility = std::make_shared<AppExecFwk::ElementName>();
    dstbMissionInfo.reservedAbility = std::make_shared<AppExecFwk::ElementName>();
    std::string ret = dstbMissionInfo.ToString();
    EXPECT_FALSE(ret.empty());
    /**
     * @tc.steps: step2. test OnChange when insertEntries is empty.
     */
    DistributedDataChangeListener distributedDataChangeListener;
    std::vector<DistributedKv::Entry> insertEntries;
    std::vector<DistributedKv::Entry> updateEntries;
    std::vector<DistributedKv::Entry> deleteEntries;
    DistributedKv::ChangeNotification changeNotification(std::move(insertEntries),
        std::move(updateEntries), std::move(deleteEntries), TEST_DEVICE_ID, false);
    distributedDataChangeListener.OnChange(changeNotification);
    DTEST_LOG << "DistributedMissionInfoTest testToString002 end" << std::endl;
}
namespace {
constexpr int32_t TEST_MISSION_ID = 100;
constexpr int32_t TEST_RUNNING_STATE = 1;
constexpr int32_t TEST_USER_ID = 100;
constexpr int32_t TEST_STACK_ID = 1;
constexpr int32_t TEST_WINDOW_MODE = 1;
constexpr int32_t TEST_BOUNDS_LEFT = 0;
constexpr int32_t TEST_BOUNDS_TOP = 0;
constexpr int32_t TEST_BOUNDS_RIGHT = 100;
constexpr int32_t TEST_BOUNDS_BOTTOM = 200;
constexpr int64_t TEST_ACTIVE_TIME = 1234567890;
constexpr int32_t TEST_DISPLAY_ID = 1;
constexpr int32_t TEST_MISSION_SIZE = 100;
constexpr int32_t TEST_CONTINUABLE = 1;
constexpr int32_t TEST_WINDOW_TYPE = 1;
constexpr int32_t TEST_MISSION_TYPE = 1;
constexpr int32_t TEST_WINDOW_TYPE_MODE = 1;
constexpr int32_t TEST_VALUE_OBJECT = 1;
constexpr int32_t TEST_VALUE_NULL = -1;
constexpr size_t TEST_MAX_COMBINED_IDS = 20;
constexpr size_t TEST_COMBINED_ID_COUNT = 3;
const std::string TEST_LABEL = "testLabel";
const std::string TEST_ICON_PATH = "/data/test/icon.png";
const std::string TEST_BUNDLE_NAME = "com.example.test";
const std::string TEST_ABILITY_NAME = "TestAbility";
const std::string TEST_MODULE_NAME = "testModule";

DstbMissionInfo CreateFullDstbMissionInfo()
{
    DstbMissionInfo info;
    info.id = TEST_MISSION_ID;
    info.runingState = TEST_RUNNING_STATE;
    info.userId = TEST_USER_ID;
    info.missionStackId = TEST_STACK_ID;
    info.combinedMissionIds = { TEST_MISSION_ID, TEST_MISSION_ID + 1, TEST_MISSION_ID + 2 };
    info.windowMode = TEST_WINDOW_MODE;
    info.boundsLeft = TEST_BOUNDS_LEFT;
    info.boundsTop = TEST_BOUNDS_TOP;
    info.boundsRight = TEST_BOUNDS_RIGHT;
    info.boundsBottom = TEST_BOUNDS_BOTTOM;
    info.baseWant = std::make_shared<AAFwk::Want>();
    info.baseWant->SetElementName("", TEST_BUNDLE_NAME, TEST_ABILITY_NAME, TEST_MODULE_NAME);
    info.topAbility = std::make_shared<AppExecFwk::ElementName>("", TEST_BUNDLE_NAME, TEST_ABILITY_NAME);
    info.baseAbility = std::make_shared<AppExecFwk::ElementName>("", TEST_BUNDLE_NAME, TEST_ABILITY_NAME);
    info.reservedAbility = std::make_shared<AppExecFwk::ElementName>("", TEST_BUNDLE_NAME, TEST_ABILITY_NAME);
    info.lastMissionActiveTime = TEST_ACTIVE_TIME;
    info.displayId = TEST_DISPLAY_ID;
    info.label = TEST_LABEL;
    info.size = TEST_MISSION_SIZE;
    info.iconPath = TEST_ICON_PATH;
    info.continuable = TEST_CONTINUABLE;
    info.windowType = TEST_WINDOW_TYPE;
    info.lockedState = true;
    info.missionType = TEST_MISSION_TYPE;
    info.windowTypeMode = TEST_WINDOW_TYPE_MODE;
    return info;
}
} // namespace

/**
 * @tc.name: testRoundTrip001
 * @tc.desc: test marshalling and ReadFromParcel with all fields filled
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testRoundTrip001, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip001 start" << std::endl;
    DstbMissionInfo dstbMissionInfo = CreateFullDstbMissionInfo();
    Parcel parcel;
    ASSERT_TRUE(dstbMissionInfo.Marshalling(parcel));
    DstbMissionInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    EXPECT_EQ(readInfo.id, TEST_MISSION_ID);
    EXPECT_EQ(readInfo.runingState, TEST_RUNNING_STATE);
    EXPECT_EQ(readInfo.userId, TEST_USER_ID);
    EXPECT_EQ(readInfo.missionStackId, TEST_STACK_ID);
    ASSERT_EQ(readInfo.combinedMissionIds.size(), TEST_COMBINED_ID_COUNT);
    EXPECT_EQ(readInfo.combinedMissionIds[0], TEST_MISSION_ID);
    EXPECT_EQ(readInfo.windowMode, TEST_WINDOW_MODE);
    EXPECT_EQ(readInfo.boundsRight, TEST_BOUNDS_RIGHT);
    EXPECT_EQ(readInfo.boundsBottom, TEST_BOUNDS_BOTTOM);
    EXPECT_EQ(readInfo.lastMissionActiveTime, TEST_ACTIVE_TIME);
    EXPECT_EQ(readInfo.displayId, TEST_DISPLAY_ID);
    EXPECT_EQ(readInfo.label, TEST_LABEL);
    EXPECT_EQ(readInfo.size, TEST_MISSION_SIZE);
    EXPECT_EQ(readInfo.iconPath, TEST_ICON_PATH);
    EXPECT_EQ(readInfo.continuable, TEST_CONTINUABLE);
    EXPECT_EQ(readInfo.windowType, TEST_WINDOW_TYPE);
    EXPECT_TRUE(readInfo.lockedState);
    EXPECT_EQ(readInfo.missionType, TEST_MISSION_TYPE);
    EXPECT_EQ(readInfo.windowTypeMode, TEST_WINDOW_TYPE_MODE);
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip001 end" << std::endl;
}

/**
 * @tc.name: testRoundTrip002
 * @tc.desc: test marshalling and Unmarshalling keeps the shared ability objects
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testRoundTrip002, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip002 start" << std::endl;
    DstbMissionInfo dstbMissionInfo = CreateFullDstbMissionInfo();
    Parcel parcel;
    ASSERT_TRUE(dstbMissionInfo.Marshalling(parcel));
    DstbMissionInfo* readInfo = DstbMissionInfo::Unmarshalling(parcel);
    ASSERT_TRUE(readInfo != nullptr);
    EXPECT_TRUE(readInfo->baseWant != nullptr);
    if (readInfo->baseWant != nullptr) {
        EXPECT_EQ(readInfo->baseWant->GetElement().GetBundleName(), TEST_BUNDLE_NAME);
    }
    EXPECT_TRUE(readInfo->topAbility != nullptr);
    if (readInfo->topAbility != nullptr) {
        EXPECT_EQ(readInfo->topAbility->GetBundleName(), TEST_BUNDLE_NAME);
        EXPECT_EQ(readInfo->topAbility->GetAbilityName(), TEST_ABILITY_NAME);
    }
    EXPECT_TRUE(readInfo->baseAbility != nullptr);
    EXPECT_TRUE(readInfo->reservedAbility != nullptr);
    delete readInfo;
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip002 end" << std::endl;
}

/**
 * @tc.name: testRoundTrip003
 * @tc.desc: test marshalling and ReadFromParcel keeps the default values
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testRoundTrip003, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip003 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    Parcel parcel;
    ASSERT_TRUE(dstbMissionInfo.Marshalling(parcel));
    DstbMissionInfo readInfo;
    readInfo.id = TEST_MISSION_ID;
    readInfo.missionStackId = TEST_STACK_ID;
    readInfo.lockedState = true;
    readInfo.baseWant = std::make_shared<AAFwk::Want>();
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    EXPECT_EQ(readInfo.id, -1);
    EXPECT_EQ(readInfo.missionStackId, -1);
    EXPECT_TRUE(readInfo.combinedMissionIds.empty());
    EXPECT_TRUE(readInfo.baseWant == nullptr);
    EXPECT_FALSE(readInfo.lockedState);
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip003 end" << std::endl;
}

/**
 * @tc.name: testRoundTrip004
 * @tc.desc: test marshalling and ReadFromParcel with only baseWant filled
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testRoundTrip004, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip004 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    dstbMissionInfo.baseWant = std::make_shared<AAFwk::Want>();
    dstbMissionInfo.baseWant->SetElementName("", TEST_BUNDLE_NAME, TEST_ABILITY_NAME, TEST_MODULE_NAME);
    Parcel parcel;
    ASSERT_TRUE(dstbMissionInfo.Marshalling(parcel));
    DstbMissionInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    EXPECT_TRUE(readInfo.baseWant != nullptr);
    EXPECT_TRUE(readInfo.topAbility == nullptr);
    EXPECT_TRUE(readInfo.baseAbility == nullptr);
    EXPECT_TRUE(readInfo.reservedAbility == nullptr);
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip004 end" << std::endl;
}

/**
 * @tc.name: testRoundTrip005
 * @tc.desc: test marshalling and ReadFromParcel with the maximum combined mission ids
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testRoundTrip005, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip005 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    for (size_t index = 0; index < TEST_MAX_COMBINED_IDS; ++index) {
        dstbMissionInfo.combinedMissionIds.emplace_back(static_cast<int32_t>(index));
    }
    Parcel parcel;
    ASSERT_TRUE(dstbMissionInfo.Marshalling(parcel));
    DstbMissionInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    ASSERT_EQ(readInfo.combinedMissionIds.size(), TEST_MAX_COMBINED_IDS);
    EXPECT_EQ(readInfo.combinedMissionIds.front(), 0);
    EXPECT_EQ(readInfo.combinedMissionIds.back(), static_cast<int32_t>(TEST_MAX_COMBINED_IDS - 1));
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip005 end" << std::endl;
}

/**
 * @tc.name: testRoundTrip006
 * @tc.desc: test marshalling and ReadFromParcel with negative values
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testRoundTrip006, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip006 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    dstbMissionInfo.id = TEST_INVALID_VALUE;
    dstbMissionInfo.boundsLeft = TEST_INVALID_VALUE;
    dstbMissionInfo.lastMissionActiveTime = TEST_INVALID_VALUE;
    dstbMissionInfo.displayId = TEST_INVALID_VALUE;
    dstbMissionInfo.size = TEST_INVALID_VALUE;
    Parcel parcel;
    ASSERT_TRUE(dstbMissionInfo.Marshalling(parcel));
    DstbMissionInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    EXPECT_EQ(readInfo.id, TEST_INVALID_VALUE);
    EXPECT_EQ(readInfo.boundsLeft, TEST_INVALID_VALUE);
    EXPECT_EQ(readInfo.lastMissionActiveTime, TEST_INVALID_VALUE);
    EXPECT_EQ(readInfo.displayId, TEST_INVALID_VALUE);
    EXPECT_EQ(readInfo.size, TEST_INVALID_VALUE);
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip006 end" << std::endl;
}

/**
 * @tc.name: testToString003
 * @tc.desc: test ToString contains the filled fields
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testToString003, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testToString003 start" << std::endl;
    DstbMissionInfo dstbMissionInfo = CreateFullDstbMissionInfo();
    std::string str = dstbMissionInfo.ToString();
    EXPECT_NE(str.find(TEST_LABEL), std::string::npos);
    EXPECT_NE(str.find(TEST_BUNDLE_NAME), std::string::npos);
    EXPECT_NE(str.find("baseWant: " + TEST_BUNDLE_NAME), std::string::npos);
    EXPECT_NE(str.find("lockedState: true"), std::string::npos);
    DTEST_LOG << "DistributedMissionInfoTest testToString003 end" << std::endl;
}

/**
 * @tc.name: testToString004
 * @tc.desc: test ToString prints nullptr for the empty ability members
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testToString004, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testToString004 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    std::string str = dstbMissionInfo.ToString();
    EXPECT_NE(str.find("baseWant: nullptr"), std::string::npos);
    EXPECT_NE(str.find("topAbility: nullptr"), std::string::npos);
    EXPECT_NE(str.find("baseAbility: nullptr"), std::string::npos);
    EXPECT_NE(str.find("reservedAbility: nullptr"), std::string::npos);
    EXPECT_NE(str.find("lockedState: false"), std::string::npos);
    DTEST_LOG << "DistributedMissionInfoTest testToString004 end" << std::endl;
}

/**
 * @tc.name: testToString005
 * @tc.desc: test ToString prints the numeric fields
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testToString005, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testToString005 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    dstbMissionInfo.id = TEST_MISSION_ID;
    dstbMissionInfo.continuable = TEST_CONTINUABLE;
    dstbMissionInfo.windowType = TEST_WINDOW_TYPE;
    std::string str = dstbMissionInfo.ToString();
    EXPECT_NE(str.find("id: " + std::to_string(TEST_MISSION_ID)), std::string::npos);
    EXPECT_NE(str.find("continuable: " + std::to_string(TEST_CONTINUABLE)), std::string::npos);
    EXPECT_NE(str.find("windowType: " + std::to_string(TEST_WINDOW_TYPE)), std::string::npos);
    DTEST_LOG << "DistributedMissionInfoTest testToString005 end" << std::endl;
}

/**
 * @tc.name: testUnmarshalling003
 * @tc.desc: test Unmarshalling returns nullptr for an empty parcel
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testUnmarshalling003, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testUnmarshalling003 start" << std::endl;
    Parcel parcel;
    DstbMissionInfo* dstbMissionInfoReturn = DstbMissionInfo::Unmarshalling(parcel);
    EXPECT_EQ(dstbMissionInfoReturn, nullptr);
    DTEST_LOG << "DistributedMissionInfoTest testUnmarshalling003 end" << std::endl;
}

/**
 * @tc.name: testUnmarshalling004
 * @tc.desc: test Unmarshalling returns nullptr when the combined mission ids are broken
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testUnmarshalling004, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testUnmarshalling004 start" << std::endl;
    Parcel parcel;
    for (size_t index = 0; index < TEST_PARCEL_WRITE_LEN; ++index) {
        parcel.WriteInt32(TEST_PARCEL_WRITE_VALUE);
    }
    DstbMissionInfo* dstbMissionInfoReturn = DstbMissionInfo::Unmarshalling(parcel);
    EXPECT_EQ(dstbMissionInfoReturn, nullptr);
    DTEST_LOG << "DistributedMissionInfoTest testUnmarshalling004 end" << std::endl;
}

/**
 * @tc.name: testWriteDstbMissionInfosToParcel003
 * @tc.desc: test WriteDstbMissionInfosToParcel writes the null flag for an empty vector
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testWriteDstbMissionInfosToParcel003, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testWriteDstbMissionInfosToParcel003 start" << std::endl;
    std::vector<DstbMissionInfo> missionInfos;
    Parcel parcel;
    ASSERT_TRUE(DstbMissionInfo::WriteDstbMissionInfosToParcel(parcel, missionInfos));
    EXPECT_EQ(parcel.ReadInt32(), TEST_VALUE_NULL);
    DTEST_LOG << "DistributedMissionInfoTest testWriteDstbMissionInfosToParcel003 end" << std::endl;
}

/**
 * @tc.name: testWriteDstbMissionInfosToParcel004
 * @tc.desc: test WriteDstbMissionInfosToParcel writes the object flag and the size
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testWriteDstbMissionInfosToParcel004, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testWriteDstbMissionInfosToParcel004 start" << std::endl;
    std::vector<DstbMissionInfo> missionInfos = { CreateFullDstbMissionInfo() };
    Parcel parcel;
    ASSERT_TRUE(DstbMissionInfo::WriteDstbMissionInfosToParcel(parcel, missionInfos));
    EXPECT_EQ(parcel.ReadInt32(), TEST_VALUE_OBJECT);
    EXPECT_EQ(parcel.ReadInt32(), 1);
    DTEST_LOG << "DistributedMissionInfoTest testWriteDstbMissionInfosToParcel004 end" << std::endl;
}

/**
 * @tc.name: testWriteDstbMissionInfosToParcel005
 * @tc.desc: test WriteDstbMissionInfosToParcel writes two missions
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testWriteDstbMissionInfosToParcel005, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testWriteDstbMissionInfosToParcel005 start" << std::endl;
    std::vector<DstbMissionInfo> missionInfos = { CreateFullDstbMissionInfo(), DstbMissionInfo() };
    Parcel parcel;
    ASSERT_TRUE(DstbMissionInfo::WriteDstbMissionInfosToParcel(parcel, missionInfos));
    EXPECT_EQ(parcel.ReadInt32(), TEST_VALUE_OBJECT);
    EXPECT_EQ(parcel.ReadInt32(), 2);
    DTEST_LOG << "DistributedMissionInfoTest testWriteDstbMissionInfosToParcel005 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel008
 * @tc.desc: test ReadDstbMissionInfosFromParcel keeps the output vector when the flag is null
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel008, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel008 start" << std::endl;
    Parcel parcel;
    parcel.WriteInt32(TEST_VALUE_NULL);
    std::vector<DstbMissionInfo> missionInfos = { DstbMissionInfo() };
    ASSERT_TRUE(DstbMissionInfo::ReadDstbMissionInfosFromParcel(parcel, missionInfos));
    EXPECT_EQ(missionInfos.size(), 1u);
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel008 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel009
 * @tc.desc: test ReadDstbMissionInfosFromParcel with two missions
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel009, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel009 start" << std::endl;
    std::vector<DstbMissionInfo> missionInfos = { CreateFullDstbMissionInfo(), CreateFullDstbMissionInfo() };
    Parcel parcel;
    ASSERT_TRUE(DstbMissionInfo::WriteDstbMissionInfosToParcel(parcel, missionInfos));
    std::vector<DstbMissionInfo> readInfos;
    ASSERT_TRUE(DstbMissionInfo::ReadDstbMissionInfosFromParcel(parcel, readInfos));
    ASSERT_EQ(readInfos.size(), 2u);
    EXPECT_EQ(readInfos[0].id, TEST_MISSION_ID);
    EXPECT_EQ(readInfos[1].label, TEST_LABEL);
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel009 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel010
 * @tc.desc: test ReadDstbMissionInfosFromParcel with a negative size
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel010, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel010 start" << std::endl;
    Parcel parcel;
    parcel.WriteInt32(TEST_VALUE_OBJECT);
    parcel.WriteInt32(TEST_INVALID_VALUE);
    std::vector<DstbMissionInfo> missionInfos;
    EXPECT_FALSE(DstbMissionInfo::ReadDstbMissionInfosFromParcel(parcel, missionInfos));
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel010 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel011
 * @tc.desc: test ReadDstbMissionInfosFromParcel with a size over the maximum
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel011, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel011 start" << std::endl;
    Parcel parcel;
    parcel.WriteInt32(TEST_VALUE_OBJECT);
    parcel.WriteInt32(Constants::Mission::GET_MAX_MISSIONS + 1);
    std::vector<DstbMissionInfo> missionInfos;
    EXPECT_FALSE(DstbMissionInfo::ReadDstbMissionInfosFromParcel(parcel, missionInfos));
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel011 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel012
 * @tc.desc: test ReadDstbMissionInfosFromParcel with a missing mission payload
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel012, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel012 start" << std::endl;
    Parcel parcel;
    parcel.WriteInt32(TEST_VALUE_OBJECT);
    parcel.WriteInt32(1);
    std::vector<DstbMissionInfo> missionInfos;
    EXPECT_FALSE(DstbMissionInfo::ReadDstbMissionInfosFromParcel(parcel, missionInfos));
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel012 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel013
 * @tc.desc: test ReadDstbMissionInfosFromParcel with an empty mission list
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel013, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel013 start" << std::endl;
    Parcel parcel;
    parcel.WriteInt32(TEST_VALUE_OBJECT);
    parcel.WriteInt32(0);
    std::vector<DstbMissionInfo> missionInfos = { DstbMissionInfo() };
    ASSERT_TRUE(DstbMissionInfo::ReadDstbMissionInfosFromParcel(parcel, missionInfos));
    EXPECT_TRUE(missionInfos.empty());
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel013 end" << std::endl;
}
/**
 * @tc.name: testRoundTrip007
 * @tc.desc: test marshalling and ReadFromParcel with only topAbility filled
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testRoundTrip007, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip007 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    dstbMissionInfo.topAbility = std::make_shared<AppExecFwk::ElementName>("", TEST_BUNDLE_NAME, TEST_ABILITY_NAME);
    Parcel parcel;
    ASSERT_TRUE(dstbMissionInfo.Marshalling(parcel));
    DstbMissionInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    EXPECT_TRUE(readInfo.baseWant == nullptr);
    EXPECT_TRUE(readInfo.topAbility != nullptr);
    EXPECT_TRUE(readInfo.baseAbility == nullptr);
    EXPECT_TRUE(readInfo.reservedAbility == nullptr);
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip007 end" << std::endl;
}

/**
 * @tc.name: testRoundTrip008
 * @tc.desc: test marshalling and ReadFromParcel with a single combined mission id
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testRoundTrip008, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip008 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    dstbMissionInfo.combinedMissionIds = { TEST_MISSION_ID };
    Parcel parcel;
    ASSERT_TRUE(dstbMissionInfo.Marshalling(parcel));
    DstbMissionInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    ASSERT_EQ(readInfo.combinedMissionIds.size(), 1u);
    EXPECT_EQ(readInfo.combinedMissionIds[0], TEST_MISSION_ID);
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip008 end" << std::endl;
}

/**
 * @tc.name: testToString006
 * @tc.desc: test ToString prints the empty label and icon path
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testToString006, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testToString006 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    std::string str = dstbMissionInfo.ToString();
    EXPECT_NE(str.find("label:  size: "), std::string::npos);
    EXPECT_NE(str.find("iconPath:  continuable: "), std::string::npos);
    DTEST_LOG << "DistributedMissionInfoTest testToString006 end" << std::endl;
}

/**
 * @tc.name: testReadDstbMissionInfosFromParcel014
 * @tc.desc: test the round trip of a single dstb mission info in a vector
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testReadDstbMissionInfosFromParcel014, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel014 start" << std::endl;
    std::vector<DstbMissionInfo> missionInfos = { CreateFullDstbMissionInfo() };
    Parcel parcel;
    ASSERT_TRUE(DstbMissionInfo::WriteDstbMissionInfosToParcel(parcel, missionInfos));
    std::vector<DstbMissionInfo> readInfos;
    ASSERT_TRUE(DstbMissionInfo::ReadDstbMissionInfosFromParcel(parcel, readInfos));
    ASSERT_EQ(readInfos.size(), 1u);
    EXPECT_EQ(readInfos[0].id, TEST_MISSION_ID);
    EXPECT_EQ(readInfos[0].label, TEST_LABEL);
    EXPECT_EQ(readInfos[0].combinedMissionIds.size(), TEST_COMBINED_ID_COUNT);
    DTEST_LOG << "DistributedMissionInfoTest testReadDstbMissionInfosFromParcel014 end" << std::endl;
}
/**
 * @tc.name: testRoundTrip009
 * @tc.desc: test marshalling and ReadFromParcel keeps the window and mission fields
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testRoundTrip009, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip009 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    dstbMissionInfo.windowMode = TEST_WINDOW_MODE;
    dstbMissionInfo.windowType = TEST_WINDOW_TYPE;
    dstbMissionInfo.windowTypeMode = TEST_WINDOW_TYPE_MODE;
    dstbMissionInfo.missionType = TEST_MISSION_TYPE;
    dstbMissionInfo.continuable = TEST_CONTINUABLE;
    Parcel parcel;
    ASSERT_TRUE(dstbMissionInfo.Marshalling(parcel));
    DstbMissionInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    EXPECT_EQ(readInfo.windowMode, TEST_WINDOW_MODE);
    EXPECT_EQ(readInfo.windowType, TEST_WINDOW_TYPE);
    EXPECT_EQ(readInfo.windowTypeMode, TEST_WINDOW_TYPE_MODE);
    EXPECT_EQ(readInfo.missionType, TEST_MISSION_TYPE);
    EXPECT_EQ(readInfo.continuable, TEST_CONTINUABLE);
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip009 end" << std::endl;
}
/**
 * @tc.name: testRoundTrip010
 * @tc.desc: test marshalling and ReadFromParcel keeps the negative bounds
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testRoundTrip010, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip010 start" << std::endl;
    DstbMissionInfo dstbMissionInfo;
    dstbMissionInfo.boundsLeft = TEST_INVALID_VALUE;
    dstbMissionInfo.boundsTop = TEST_INVALID_VALUE;
    dstbMissionInfo.boundsRight = TEST_INVALID_VALUE;
    dstbMissionInfo.boundsBottom = TEST_INVALID_VALUE;
    Parcel parcel;
    ASSERT_TRUE(dstbMissionInfo.Marshalling(parcel));
    DstbMissionInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    EXPECT_EQ(readInfo.boundsLeft, TEST_INVALID_VALUE);
    EXPECT_EQ(readInfo.boundsTop, TEST_INVALID_VALUE);
    EXPECT_EQ(readInfo.boundsRight, TEST_INVALID_VALUE);
    EXPECT_EQ(readInfo.boundsBottom, TEST_INVALID_VALUE);
    DTEST_LOG << "DistributedMissionInfoTest testRoundTrip010 end" << std::endl;
}

/**
 * @tc.name: testToString007
 * @tc.desc: test ToString prints the reserved ability bundle name
 * @tc.type: FUNC
 */
HWTEST_F(DistributedMissionInfoTest, testToString007, TestSize.Level3)
{
    DTEST_LOG << "DistributedMissionInfoTest testToString007 start" << std::endl;
    DstbMissionInfo dstbMissionInfo = CreateFullDstbMissionInfo();
    std::string str = dstbMissionInfo.ToString();
    EXPECT_NE(str.find("reservedAbility: " + TEST_BUNDLE_NAME), std::string::npos);
    EXPECT_NE(str.find("topAbility: " + TEST_BUNDLE_NAME), std::string::npos);
    DTEST_LOG << "DistributedMissionInfoTest testToString007 end" << std::endl;
}
} // DistributedSchedule
} // namespace OHOS