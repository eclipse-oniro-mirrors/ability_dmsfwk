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

#include "mission_changed_notify_test.h"

#include "dtbschedmgr_log.h"
#include "mock_remote_stub.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const int32_t WAITTIME = 2000;
const std::u16string TEST_DEVICEID = u"test_device_id";
const std::u16string TEST_DEVICEID_TO_RETURN_FALSE = u"deviceId to return false";
const std::u16string EMPTY_DEVICEID = u"";
const int32_t TEST_MISSION_ID = 100;
const int32_t TEST_NET_STATE = 1;
}

void MissionChangedNotifyTest::SetUpTestCase()
{
    DTEST_LOG << "MissionChangedNotifyTest::SetUpTestCase" << std::endl;
}

void MissionChangedNotifyTest::TearDownTestCase()
{
    DTEST_LOG << "MissionChangedNotifyTest::TearDownTestCase" << std::endl;
}

void MissionChangedNotifyTest::SetUp()
{
    DTEST_LOG << "MissionChangedNotifyTest::SetUp" << std::endl;
}

void MissionChangedNotifyTest::TearDown()
{
    usleep(WAITTIME);
    DTEST_LOG << "MissionChangedNotifyTest::TearDown" << std::endl;
}

/**
 * @tc.name: NotifyMissionsChanged_001
 * @tc.desc: test NotifyMissionsChanged with nullptr remoteObject
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifyMissionsChanged_001, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifyMissionsChanged_001 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = nullptr;
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifyMissionsChanged(remoteObject, TEST_DEVICEID));
    DTEST_LOG << "MissionChangedNotifyTest NotifyMissionsChanged_001 end" << std::endl;
}

/**
 * @tc.name: NotifyMissionsChanged_002
 * @tc.desc: test NotifyMissionsChanged with valid remoteObject
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifyMissionsChanged_002, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifyMissionsChanged_002 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = new MockRemoteStub();
    ASSERT_NE(remoteObject, nullptr);
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifyMissionsChanged(remoteObject, TEST_DEVICEID));
    DTEST_LOG << "MissionChangedNotifyTest NotifyMissionsChanged_002 end" << std::endl;
}

/**
 * @tc.name: NotifyMissionsChanged_003
 * @tc.desc: test NotifyMissionsChanged with empty deviceId
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifyMissionsChanged_003, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifyMissionsChanged_003 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = new MockRemoteStub();
    ASSERT_NE(remoteObject, nullptr);
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifyMissionsChanged(remoteObject, EMPTY_DEVICEID));
    DTEST_LOG << "MissionChangedNotifyTest NotifyMissionsChanged_003 end" << std::endl;
}

/**
 * @tc.name: NotifyMissionsChanged_004
 * @tc.desc: test NotifyMissionsChanged with remoteObject returning false on SendRequest
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifyMissionsChanged_004, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifyMissionsChanged_004 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = new MockRemoteStub();
    ASSERT_NE(remoteObject, nullptr);
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifyMissionsChanged(remoteObject, TEST_DEVICEID_TO_RETURN_FALSE));
    DTEST_LOG << "MissionChangedNotifyTest NotifyMissionsChanged_004 end" << std::endl;
}

/**
 * @tc.name: NotifySnapshot_001
 * @tc.desc: test NotifySnapshot with nullptr remoteObject
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifySnapshot_001, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifySnapshot_001 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = nullptr;
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifySnapshot(remoteObject, TEST_DEVICEID, TEST_MISSION_ID));
    DTEST_LOG << "MissionChangedNotifyTest NotifySnapshot_001 end" << std::endl;
}

/**
 * @tc.name: NotifySnapshot_002
 * @tc.desc: test NotifySnapshot with valid remoteObject and missionId
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifySnapshot_002, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifySnapshot_002 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = new MockRemoteStub();
    ASSERT_NE(remoteObject, nullptr);
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifySnapshot(remoteObject, TEST_DEVICEID, TEST_MISSION_ID));
    DTEST_LOG << "MissionChangedNotifyTest NotifySnapshot_002 end" << std::endl;
}

/**
 * @tc.name: NotifySnapshot_003
 * @tc.desc: test NotifySnapshot with invalid missionId
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifySnapshot_003, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifySnapshot_003 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = new MockRemoteStub();
    ASSERT_NE(remoteObject, nullptr);
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifySnapshot(remoteObject, TEST_DEVICEID, -1));
    DTEST_LOG << "MissionChangedNotifyTest NotifySnapshot_003 end" << std::endl;
}

/**
 * @tc.name: NotifySnapshot_004
 * @tc.desc: test NotifySnapshot with remoteObject returning false on SendRequest
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifySnapshot_004, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifySnapshot_004 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = new MockRemoteStub();
    ASSERT_NE(remoteObject, nullptr);
    EXPECT_NO_FATAL_FAILURE(
        MissionChangedNotify::NotifySnapshot(remoteObject, TEST_DEVICEID_TO_RETURN_FALSE, TEST_MISSION_ID));
    DTEST_LOG << "MissionChangedNotifyTest NotifySnapshot_004 end" << std::endl;
}

/**
 * @tc.name: NotifyNetDisconnect_001
 * @tc.desc: test NotifyNetDisconnect with nullptr remoteObject
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifyNetDisconnect_001, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifyNetDisconnect_001 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = nullptr;
    EXPECT_NO_FATAL_FAILURE(
        MissionChangedNotify::NotifyNetDisconnect(remoteObject, TEST_DEVICEID, TEST_NET_STATE));
    DTEST_LOG << "MissionChangedNotifyTest NotifyNetDisconnect_001 end" << std::endl;
}

/**
 * @tc.name: NotifyNetDisconnect_002
 * @tc.desc: test NotifyNetDisconnect with valid remoteObject and state
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifyNetDisconnect_002, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifyNetDisconnect_002 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = new MockRemoteStub();
    ASSERT_NE(remoteObject, nullptr);
    EXPECT_NO_FATAL_FAILURE(
        MissionChangedNotify::NotifyNetDisconnect(remoteObject, TEST_DEVICEID, TEST_NET_STATE));
    DTEST_LOG << "MissionChangedNotifyTest NotifyNetDisconnect_002 end" << std::endl;
}

/**
 * @tc.name: NotifyNetDisconnect_003
 * @tc.desc: test NotifyNetDisconnect with state zero
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifyNetDisconnect_003, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifyNetDisconnect_003 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = new MockRemoteStub();
    ASSERT_NE(remoteObject, nullptr);
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifyNetDisconnect(remoteObject, TEST_DEVICEID, 0));
    DTEST_LOG << "MissionChangedNotifyTest NotifyNetDisconnect_003 end" << std::endl;
}

/**
 * @tc.name: NotifyNetDisconnect_004
 * @tc.desc: test NotifyNetDisconnect with remoteObject returning false on SendRequest
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifyNetDisconnect_004, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifyNetDisconnect_004 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = new MockRemoteStub();
    ASSERT_NE(remoteObject, nullptr);
    EXPECT_NO_FATAL_FAILURE(
        MissionChangedNotify::NotifyNetDisconnect(remoteObject, TEST_DEVICEID_TO_RETURN_FALSE, TEST_NET_STATE));
    DTEST_LOG << "MissionChangedNotifyTest NotifyNetDisconnect_004 end" << std::endl;
}

/**
 * @tc.name: NotifyAll_001
 * @tc.desc: test calling all three notify methods in sequence with valid object
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifyAll_001, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifyAll_001 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = new MockRemoteStub();
    ASSERT_NE(remoteObject, nullptr);
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifyMissionsChanged(remoteObject, TEST_DEVICEID));
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifySnapshot(remoteObject, TEST_DEVICEID, TEST_MISSION_ID));
    EXPECT_NO_FATAL_FAILURE(
        MissionChangedNotify::NotifyNetDisconnect(remoteObject, TEST_DEVICEID, TEST_NET_STATE));
    DTEST_LOG << "MissionChangedNotifyTest NotifyAll_001 end" << std::endl;
}

/**
 * @tc.name: NotifyAll_002
 * @tc.desc: test calling all three notify methods with nullptr
 * @tc.type: FUNC
 */
HWTEST_F(MissionChangedNotifyTest, NotifyAll_002, TestSize.Level3)
{
    DTEST_LOG << "MissionChangedNotifyTest NotifyAll_002 begin" << std::endl;
    sptr<IRemoteObject> remoteObject = nullptr;
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifyMissionsChanged(remoteObject, TEST_DEVICEID));
    EXPECT_NO_FATAL_FAILURE(MissionChangedNotify::NotifySnapshot(remoteObject, TEST_DEVICEID, TEST_MISSION_ID));
    EXPECT_NO_FATAL_FAILURE(
        MissionChangedNotify::NotifyNetDisconnect(remoteObject, TEST_DEVICEID, TEST_NET_STATE));
    DTEST_LOG << "MissionChangedNotifyTest NotifyAll_002 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
