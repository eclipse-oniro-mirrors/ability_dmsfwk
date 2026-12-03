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

#include "notifier_info_test.h"

#include "iremote_object.h"
#include "mock_remote_stub.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const std::string CB_TYPE_CONNECT = "deviceSelected";
const std::string CB_TYPE_DISCONNECT = "deviceUnselected";
const std::string CALLBACK_TYPE1 = "deviceSelected";
const std::string CALLBACK_TYPE2 = "deviceUnselected";
const std::string INVALID_CALLBACK_TYPE = "deviceCancel";
const std::string EMPTY_CALLBACK_TYPE = "";
const std::string TEST_DEVICE_ID = "test deviceId";
}

void NotifierInfoTest::SetUpTestCase()
{
    DTEST_LOG << "NotifierInfoTest::SetUpTestCase" << std::endl;
}

void NotifierInfoTest::TearDownTestCase()
{
    DTEST_LOG << "NotifierInfoTest::TearDownTestCase" << std::endl;
}

void NotifierInfoTest::SetUp()
{
    notifierInfo_ = NotifierInfo();
    DTEST_LOG << "NotifierInfoTest::SetUp" << std::endl;
}

void NotifierInfoTest::TearDown()
{
    DTEST_LOG << "NotifierInfoTest::TearDown" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_001
 * @tc.desc: empty map IsNotifierMapEmpty returns true
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_001, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest_001 begin" << std::endl;
    NotifierInfo info;
    EXPECT_TRUE(info.IsNotifierMapEmpty());
    EXPECT_EQ(info.GetNotifier(CB_TYPE_CONNECT), nullptr);
    DTEST_LOG << "NotifierInfoTest_001 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_002
 * @tc.desc: SetNotifier/GetNotifier round trip
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_002, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest_002 begin" << std::endl;
    NotifierInfo info;
    sptr<IRemoteObject> notifier = new MockRemoteStub();
    info.SetNotifier(CB_TYPE_CONNECT, notifier);
    EXPECT_FALSE(info.IsNotifierMapEmpty());
    EXPECT_EQ(info.GetNotifier(CB_TYPE_CONNECT), notifier);
    DTEST_LOG << "NotifierInfoTest_002 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_003
 * @tc.desc: GetNotifier returns nullptr for unknown cbType
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_003, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest_003 begin" << std::endl;
    NotifierInfo info;
    sptr<IRemoteObject> notifier = new MockRemoteStub();
    info.SetNotifier(CB_TYPE_CONNECT, notifier);
    EXPECT_EQ(info.GetNotifier(CB_TYPE_DISCONNECT), nullptr);
    DTEST_LOG << "NotifierInfoTest_003 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_004
 * @tc.desc: DeleteNotifier removes entry
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_004, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest_004 begin" << std::endl;
    NotifierInfo info;
    sptr<IRemoteObject> notifier = new MockRemoteStub();
    info.SetNotifier(CB_TYPE_CONNECT, notifier);
    info.DeleteNotifier(CB_TYPE_CONNECT);
    EXPECT_EQ(info.GetNotifier(CB_TYPE_CONNECT), nullptr);
    EXPECT_TRUE(info.IsNotifierMapEmpty());
    DTEST_LOG << "NotifierInfoTest_004 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_005
 * @tc.desc: DeleteNotifier on unknown cbType does nothing
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_005, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest_005 begin" << std::endl;
    NotifierInfo info;
    sptr<IRemoteObject> notifier = new MockRemoteStub();
    info.SetNotifier(CB_TYPE_CONNECT, notifier);
    info.DeleteNotifier(CB_TYPE_DISCONNECT);
    EXPECT_FALSE(info.IsNotifierMapEmpty());
    DTEST_LOG << "NotifierInfoTest_005 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_006
 * @tc.desc: QueryNotifier returns true for existing, false for unknown
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_006, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest_006 begin" << std::endl;
    NotifierInfo info;
    sptr<IRemoteObject> notifier = new MockRemoteStub();
    info.SetNotifier(CB_TYPE_CONNECT, notifier);
    EXPECT_TRUE(info.QueryNotifier(notifier));
    sptr<IRemoteObject> other = new MockRemoteStub();
    EXPECT_FALSE(info.QueryNotifier(other));
    DTEST_LOG << "NotifierInfoTest_006 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_007
 * @tc.desc: QueryNotifier on empty map returns false
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_007, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest_007 begin" << std::endl;
    NotifierInfo info;
    sptr<IRemoteObject> notifier = new MockRemoteStub();
    EXPECT_FALSE(info.QueryNotifier(notifier));
    DTEST_LOG << "NotifierInfoTest_007 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_008
 * @tc.desc: SetConnectStatusInfo/GetConnectStatusInfo round trip
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_008, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest_008 begin" << std::endl;
    NotifierInfo info;
    EXPECT_EQ(info.GetConnectStatusInfo(), nullptr);
    auto statusInfo = std::make_shared<ConnectStatusInfo>("dev", DeviceConnectStatus::CONNECTED);
    info.SetConnectStatusInfo(statusInfo);
    EXPECT_EQ(info.GetConnectStatusInfo(), statusInfo);
    EXPECT_EQ(info.GetConnectStatusInfo()->GetDeviceId(), "dev");
    DTEST_LOG << "NotifierInfoTest_008 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_009
 * @tc.desc: RemoveDeathRecipient with empty cbType removes from all notifiers
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_009, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest_009 begin" << std::endl;
    NotifierInfo info;
    sptr<IRemoteObject> notifier = new MockRemoteStub();
    info.SetNotifier(CB_TYPE_CONNECT, notifier);
    sptr<IRemoteObject::DeathRecipient> recipient = new NotifierDeathRecipient();
    EXPECT_NO_FATAL_FAILURE(info.RemoveDeathRecipient(recipient, ""));
    DTEST_LOG << "NotifierInfoTest_009 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_010
 * @tc.desc: RemoveDeathRecipient with specific cbType removes only that notifier's recipient
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_010, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest_010 begin" << std::endl;
    NotifierInfo info;
    sptr<IRemoteObject> notifier = new MockRemoteStub();
    info.SetNotifier(CB_TYPE_CONNECT, notifier);
    sptr<IRemoteObject::DeathRecipient> recipient = new NotifierDeathRecipient();
    EXPECT_NO_FATAL_FAILURE(info.RemoveDeathRecipient(recipient, CB_TYPE_CONNECT));
    EXPECT_NO_FATAL_FAILURE(info.RemoveDeathRecipient(recipient, CB_TYPE_DISCONNECT));
    DTEST_LOG << "NotifierInfoTest_010 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_011
 * @tc.desc: test IsNotifierMapEmpty with non-empty map
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_011, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_011 begin" << std::endl;
    sptr<MockRemoteStub> mockStub = new MockRemoteStub();
    notifierInfo_.SetNotifier(CALLBACK_TYPE1, mockStub->AsObject());
    bool result = notifierInfo_.IsNotifierMapEmpty();
    EXPECT_EQ(false, result);
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_011 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_012
 * @tc.desc: test IsNotifierMapEmpty after adding and removing notifier
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_012, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_012 begin" << std::endl;
    sptr<MockRemoteStub> mockStub = new MockRemoteStub();
    notifierInfo_.SetNotifier(CALLBACK_TYPE1, mockStub->AsObject());
    EXPECT_EQ(false, notifierInfo_.IsNotifierMapEmpty());
    notifierInfo_.DeleteNotifier(CALLBACK_TYPE1);
    EXPECT_EQ(true, notifierInfo_.IsNotifierMapEmpty());
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_012 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_013
 * @tc.desc: test RemoveDeathRecipient with empty cbType (removes from all notifiers)
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_013, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_013 begin" << std::endl;
    sptr<MockRemoteStub> mockStub1 = new MockRemoteStub();
    sptr<MockRemoteStub> mockStub2 = new MockRemoteStub();
    notifierInfo_.SetNotifier(CALLBACK_TYPE1, mockStub1->AsObject());
    notifierInfo_.SetNotifier(CALLBACK_TYPE2, mockStub2->AsObject());
    sptr<IRemoteObject::DeathRecipient> deathRecipient = nullptr;
    notifierInfo_.RemoveDeathRecipient(deathRecipient, EMPTY_CALLBACK_TYPE);
    EXPECT_NE(nullptr, notifierInfo_.GetNotifier(CALLBACK_TYPE1));
    EXPECT_NE(nullptr, notifierInfo_.GetNotifier(CALLBACK_TYPE2));
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_013 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_014
 * @tc.desc: test RemoveDeathRecipient with specific cbType
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_014, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_014 begin" << std::endl;
    sptr<MockRemoteStub> mockStub1 = new MockRemoteStub();
    sptr<MockRemoteStub> mockStub2 = new MockRemoteStub();
    notifierInfo_.SetNotifier(CALLBACK_TYPE1, mockStub1->AsObject());
    notifierInfo_.SetNotifier(CALLBACK_TYPE2, mockStub2->AsObject());
    sptr<IRemoteObject::DeathRecipient> deathRecipient = nullptr;
    notifierInfo_.RemoveDeathRecipient(deathRecipient, CALLBACK_TYPE1);
    EXPECT_NE(nullptr, notifierInfo_.GetNotifier(CALLBACK_TYPE1));
    EXPECT_NE(nullptr, notifierInfo_.GetNotifier(CALLBACK_TYPE2));
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_014 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_015
 * @tc.desc: test RemoveDeathRecipient with non-existent cbType
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_015, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_015 begin" << std::endl;
    sptr<IRemoteObject::DeathRecipient> deathRecipient = nullptr;
    notifierInfo_.RemoveDeathRecipient(deathRecipient, INVALID_CALLBACK_TYPE);
    EXPECT_EQ(nullptr, notifierInfo_.GetNotifier(INVALID_CALLBACK_TYPE));
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_015 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_016
 * @tc.desc: test GetConnectStatusInfo when not set
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_016, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_016 begin" << std::endl;
    notifierInfo_.connectStatusInfo_ = nullptr;
    std::shared_ptr<ConnectStatusInfo> result = notifierInfo_.GetConnectStatusInfo();
    EXPECT_EQ(nullptr, result);
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_016 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_017
 * @tc.desc: test SetConnectStatusInfo and GetConnectStatusInfo
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_017, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_017 begin" << std::endl;
    std::shared_ptr<ConnectStatusInfo> connectStatusInfo =
        std::make_shared<ConnectStatusInfo>(TEST_DEVICE_ID, DeviceConnectStatus::CONNECTING);
    notifierInfo_.SetConnectStatusInfo(connectStatusInfo);
    std::shared_ptr<ConnectStatusInfo> result = notifierInfo_.GetConnectStatusInfo();
    ASSERT_NE(nullptr, result);
    EXPECT_EQ(TEST_DEVICE_ID, result->GetDeviceId());
    EXPECT_EQ(DeviceConnectStatus::CONNECTING, result->GetDeviceConnectStatus());
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_017 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_018
 * @tc.desc: test SetConnectStatusInfo with nullptr
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_018, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_018 begin" << std::endl;
    std::shared_ptr<ConnectStatusInfo> connectStatusInfo =
        std::make_shared<ConnectStatusInfo>(TEST_DEVICE_ID, DeviceConnectStatus::IDLE);
    notifierInfo_.SetConnectStatusInfo(connectStatusInfo);
    notifierInfo_.SetConnectStatusInfo(nullptr);
    std::shared_ptr<ConnectStatusInfo> result = notifierInfo_.GetConnectStatusInfo();
    EXPECT_EQ(nullptr, result);
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_018 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_019
 * @tc.desc: test overwriting a notifier with the same callback type
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_019, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_019 begin" << std::endl;
    sptr<MockRemoteStub> mockStub1 = new MockRemoteStub();
    sptr<MockRemoteStub> mockStub2 = new MockRemoteStub();
    notifierInfo_.SetNotifier(CALLBACK_TYPE1, mockStub1->AsObject());
    notifierInfo_.SetNotifier(CALLBACK_TYPE1, mockStub2->AsObject());
    sptr<IRemoteObject> result = notifierInfo_.GetNotifier(CALLBACK_TYPE1);
    EXPECT_EQ(mockStub2->AsObject(), result);
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_019 end" << std::endl;
}

/**
 * @tc.name: NotifierInfoTest_020
 * @tc.desc: test clearing notifierMap_ directly and checking IsNotifierMapEmpty
 * @tc.type: FUNC
 */
HWTEST_F(NotifierInfoTest, NotifierInfoTest_020, TestSize.Level3)
{
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_020 begin" << std::endl;
    sptr<MockRemoteStub> mockStub = new MockRemoteStub();
    notifierInfo_.SetNotifier(CALLBACK_TYPE1, mockStub->AsObject());
    EXPECT_EQ(false, notifierInfo_.IsNotifierMapEmpty());
    notifierInfo_.notifierMap_.clear();
    EXPECT_EQ(true, notifierInfo_.IsNotifierMapEmpty());
    DTEST_LOG << "NotifierInfoTest NotifierInfoTest_020 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
