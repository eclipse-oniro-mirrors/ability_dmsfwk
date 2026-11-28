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

#include "notifier_death_recipient_test.h"

#include "iremote_object.h"
#include "mock_remote_stub.h"
#include "refbase.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const std::string CALLBACK_TYPE1 = "deviceSelected";
const std::string CALLBACK_TYPE2 = "deviceUnselected";
}

void NotifierDeathRecipientTest::SetUpTestCase()
{
    DTEST_LOG << "NotifierDeathRecipientTest::SetUpTestCase" << std::endl;
}

void NotifierDeathRecipientTest::TearDownTestCase()
{
    DTEST_LOG << "NotifierDeathRecipientTest::TearDownTestCase" << std::endl;
}

void NotifierDeathRecipientTest::SetUp()
{
    notifierDeathRecipient_ = new NotifierDeathRecipient();
    DTEST_LOG << "NotifierDeathRecipientTest::SetUp" << std::endl;
}

void NotifierDeathRecipientTest::TearDown()
{
    DTEST_LOG << "NotifierDeathRecipientTest::TearDown" << std::endl;
}

/**
 * @tc.name: NotifierDeathRecipientTest_001
 * @tc.desc: construct and destruct does not crash
 * @tc.type: FUNC
 */
HWTEST_F(NotifierDeathRecipientTest, NotifierDeathRecipientTest_001, TestSize.Level3)
{
    DTEST_LOG << "NotifierDeathRecipientTest_001 begin" << std::endl;
    auto* recipient = new NotifierDeathRecipient();
    ASSERT_NE(recipient, nullptr);
    delete recipient;
    DTEST_LOG << "NotifierDeathRecipientTest_001 end" << std::endl;
}

/**
 * @tc.name: NotifierDeathRecipientTest_002
 * @tc.desc: OnRemoteDied with null remote (promote returns null) does not crash
 * @tc.type: FUNC
 */
HWTEST_F(NotifierDeathRecipientTest, NotifierDeathRecipientTest_002, TestSize.Level3)
{
    DTEST_LOG << "NotifierDeathRecipientTest_002 begin" << std::endl;
    NotifierDeathRecipient recipient;
    wptr<IRemoteObject> nullRemote;
    EXPECT_NO_FATAL_FAILURE(recipient.OnRemoteDied(nullRemote));
    DTEST_LOG << "NotifierDeathRecipientTest_002 end" << std::endl;
}

/**
 * @tc.name: NotifierDeathRecipientTest_003
 * @tc.desc: OnRemoteDied with a valid remote object does not crash
 * @tc.type: FUNC
 */
HWTEST_F(NotifierDeathRecipientTest, NotifierDeathRecipientTest_003, TestSize.Level3)
{
    DTEST_LOG << "NotifierDeathRecipientTest_003 begin" << std::endl;
    NotifierDeathRecipient recipient;
    sptr<IRemoteObject> remote = new MockRemoteStub();
    wptr<IRemoteObject> weakRemote = remote;
    EXPECT_NO_FATAL_FAILURE(recipient.OnRemoteDied(weakRemote));
    DTEST_LOG << "NotifierDeathRecipientTest_003 end" << std::endl;
}

/**
 * @tc.name: NotifierDeathRecipientTest_004
 * @tc.desc: test OnRemoteDied with a real notifier that is registered in service
 * @tc.type: FUNC
 */
HWTEST_F(NotifierDeathRecipientTest, NotifierDeathRecipientTest_004, TestSize.Level3)
{
    DTEST_LOG << "NotifierDeathRecipientTest NotifierDeathRecipientTest_004 begin" << std::endl;
    ASSERT_NE(nullptr, notifierDeathRecipient_);
    auto& service = DistributedAbilityManagerService::GetInstance();
    sptr<MockRemoteStub> mockStub = new MockRemoteStub();
    std::unique_ptr<NotifierInfo> notifierInfo = std::make_unique<NotifierInfo>();
    notifierInfo->SetNotifier(CALLBACK_TYPE1, mockStub->AsObject());
    int32_t testToken = 9999;
    service.callbackMap_[testToken] = std::move(notifierInfo);
    wptr<IRemoteObject> remote = mockStub->AsObject();
    notifierDeathRecipient_->OnRemoteDied(remote);
    EXPECT_NE(nullptr, remote.promote());
    service.callbackMap_.erase(testToken);
    DTEST_LOG << "NotifierDeathRecipientTest NotifierDeathRecipientTest_004 end" << std::endl;
}

/**
 * @tc.name: NotifierDeathRecipientTest_005
 * @tc.desc: test multiple OnRemoteDied calls with different remotes
 * @tc.type: FUNC
 */
HWTEST_F(NotifierDeathRecipientTest, NotifierDeathRecipientTest_005, TestSize.Level3)
{
    DTEST_LOG << "NotifierDeathRecipientTest NotifierDeathRecipientTest_005 begin" << std::endl;
    ASSERT_NE(nullptr, notifierDeathRecipient_);
    sptr<MockRemoteStub> mockStub1 = new MockRemoteStub();
    sptr<MockRemoteStub> mockStub2 = new MockRemoteStub();
    wptr<IRemoteObject> remote1 = mockStub1->AsObject();
    wptr<IRemoteObject> remote2 = mockStub2->AsObject();
    notifierDeathRecipient_->OnRemoteDied(remote1);
    notifierDeathRecipient_->OnRemoteDied(remote2);
    EXPECT_NE(nullptr, remote1.promote());
    EXPECT_NE(nullptr, remote2.promote());
    DTEST_LOG << "NotifierDeathRecipientTest NotifierDeathRecipientTest_005 end" << std::endl;
}

/**
 * @tc.name: NotifierDeathRecipientTest_006
 * @tc.desc: test creating multiple DeathRecipient instances
 * @tc.type: FUNC
 */
HWTEST_F(NotifierDeathRecipientTest, NotifierDeathRecipientTest_006, TestSize.Level3)
{
    DTEST_LOG << "NotifierDeathRecipientTest NotifierDeathRecipientTest_006 begin" << std::endl;
    sptr<NotifierDeathRecipient> deathRecipient1 = new NotifierDeathRecipient();
    sptr<NotifierDeathRecipient> deathRecipient2 = new NotifierDeathRecipient();
    ASSERT_NE(nullptr, deathRecipient1);
    ASSERT_NE(nullptr, deathRecipient2);
    wptr<IRemoteObject> remote = nullptr;
    deathRecipient1->OnRemoteDied(remote);
    deathRecipient2->OnRemoteDied(remote);
    DTEST_LOG << "NotifierDeathRecipientTest NotifierDeathRecipientTest_006 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
