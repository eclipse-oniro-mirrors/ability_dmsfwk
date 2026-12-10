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

#include <gmock/gmock.h>

#include "mission/notification/dms_continue_send_manager.h"
#include "mission/notification/dms_continue_send_strategy.h"
#include "mock/dms_continue_condition_manager_mock.h"
#include "dtbschedmgr_log.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const int32_t WAITTIME = 2000;
const int32_t DEFAULT_USER_ID = 100;
const int32_t TEST_MISSION_ID = 1;
}

class ContinueSendStrategyExtTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        DTEST_LOG << "ContinueSendStrategyExtTest::SetUpTestCase" << std::endl;
        condMgrMock_ = std::make_shared<NiceMock<DmsContinueConditionMgrMock>>();
        IDmsContinueConditionMgr::conditionMgrMock = condMgrMock_;
        ON_CALL(*condMgrMock_, IsScreenLocked()).WillByDefault(Return(false));
        ON_CALL(*condMgrMock_, CheckSystemSendCondition(_)).WillByDefault(Return(false));
        ON_CALL(*condMgrMock_, CheckMissionSendCondition(_, _)).WillByDefault(Return(false));
        sendMgr_ = std::make_shared<DMSContinueSendMgr>();
        ASSERT_NE(sendMgr_, nullptr);
        sendMgr_->Init(DEFAULT_USER_ID);
    }
    static void TearDownTestCase()
    {
        DTEST_LOG << "ContinueSendStrategyExtTest::TearDownTestCase" << std::endl;
        if (sendMgr_ != nullptr) {
            sendMgr_->UnInit();
            sendMgr_ = nullptr;
        }
        IDmsContinueConditionMgr::conditionMgrMock = nullptr;
        condMgrMock_ = nullptr;
    }
    void SetUp()
    {
        DTEST_LOG << "ContinueSendStrategyExtTest::SetUp" << std::endl;
        ASSERT_NE(condMgrMock_, nullptr);
        ::testing::Mock::VerifyAndClearExpectations(condMgrMock_.get());
        ON_CALL(*condMgrMock_, IsScreenLocked()).WillByDefault(Return(false));
        DmsContinueConditionMgr::GetInstance().SetIsScreenLocked(false);
    }
    void TearDown()
    {
        usleep(WAITTIME);
        DTEST_LOG << "ContinueSendStrategyExtTest::TearDown" << std::endl;
    }
    static inline std::shared_ptr<DMSContinueSendMgr> sendMgr_ = nullptr;
    static inline std::shared_ptr<NiceMock<DmsContinueConditionMgrMock>> condMgrMock_ = nullptr;
};

static MissionStatus MakeExtTestStatus()
{
    return { DEFAULT_USER_ID, TEST_MISSION_ID, "bundle", "module", "ability", false, 0, false,
        AAFwk::ContinueState::CONTINUESTATE_ACTIVE };
}

/**
 * @tc.name: ContinueSendContext_SetStrategy_Nullptr_ext_001
 * @tc.desc: test SetStrategy with nullptr then ExecuteSendStrategy returns ERR_NULL_OBJECT
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_SetStrategy_Nullptr_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_SetStrategy_Nullptr_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(nullptr);
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_SetStrategy_Nullptr_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_SetStrategy_ValidThenExecute_ext_001
 * @tc.desc: test SetStrategy with valid strategy then ExecuteSendStrategy succeeds
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_SetStrategy_ValidThenExecute_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendContext_SetStrategy_ValidThenExecute_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyTimeout>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendContext_SetStrategy_ValidThenExecute_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ExecuteNoStrategy_ext_001
 * @tc.desc: test ExecuteSendStrategy without setting strategy returns ERR_NULL_OBJECT
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ExecuteNoStrategy_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteNoStrategy_ext_001 begin" << std::endl;
    ContinueSendContext context;
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteNoStrategy_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ExecuteFocused_ext_001
 * @tc.desc: test ContinueSendContext ExecuteSendStrategy with Focused strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ExecuteFocused_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteFocused_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyFocused>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteFocused_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ExecuteUnfocused_ext_001
 * @tc.desc: test ContinueSendContext ExecuteSendStrategy with Unfocused strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ExecuteUnfocused_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteUnfocused_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyUnfocused>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType),
        SendStrategyUnfocused::SKIP_UNFOCUSED_TYPE);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteUnfocused_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ExecuteDestoryed_ext_001
 * @tc.desc: test ContinueSendContext ExecuteSendStrategy with Destoryed strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ExecuteDestoryed_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteDestoryed_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyDestoryed>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteDestoryed_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ExecuteBackground_ext_001
 * @tc.desc: test ContinueSendContext ExecuteSendStrategy with Background strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ExecuteBackground_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteBackground_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyBackground>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    context.ExecuteSendStrategy(MakeExtTestStatus(), sendType);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteBackground_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ExecuteActive_ext_001
 * @tc.desc: test ContinueSendContext ExecuteSendStrategy with Active strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ExecuteActive_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteActive_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyActive>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteActive_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ExecuteInactive_ext_001
 * @tc.desc: test ContinueSendContext ExecuteSendStrategy with Inactive strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ExecuteInactive_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteInactive_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyInactive>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteInactive_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ExecuteTimeout_ext_001
 * @tc.desc: test ContinueSendContext ExecuteSendStrategy with Timeout strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ExecuteTimeout_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteTimeout_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyTimeout>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteTimeout_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ExecuteMMI_ext_001
 * @tc.desc: test ContinueSendContext ExecuteSendStrategy with MMI strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ExecuteMMI_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteMMI_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyMMI>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteMMI_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ExecuteContinueSwitchOff_ext_001
 * @tc.desc: test ContinueSendContext ExecuteSendStrategy with ContinueSwitchOff strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ExecuteContinueSwitchOff_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteContinueSwitchOff_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyContinueSwitchOff>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ExecuteContinueSwitchOff_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_ReplaceStrategy_ext_001
 * @tc.desc: test replacing strategy in ContinueSendContext
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_ReplaceStrategy_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ReplaceStrategy_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyTimeout>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    context.SetStrategy(std::make_shared<SendStrategyContinueSwitchOff>(sendMgr_));
    sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_ReplaceStrategy_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyFocused_Execute_ext_001
 * @tc.desc: test SendStrategyFocused ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyFocused_Execute_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyFocused_Execute_ext_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyFocused>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyFocused_Execute_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyFocused_ExpiredWeakPtr_ext_001
 * @tc.desc: test SendStrategyFocused ExecuteSendStrategy with expired weak_ptr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyFocused_ExpiredWeakPtr_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyFocused_ExpiredWeakPtr_ext_001 begin" << std::endl;
    auto expiredMgr = std::make_shared<DMSContinueSendMgr>();
    auto strategy = std::make_shared<SendStrategyFocused>(expiredMgr);
    expiredMgr = nullptr;
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyFocused_ExpiredWeakPtr_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyFocused_WithScreenLockedHandler_ext_001
 * @tc.desc: test SendStrategyFocused with screenLockedHandler set
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyFocused_WithScreenLockedHandler_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyFocused_WithScreenLockedHandler_ext_001 begin" << std::endl;
    std::shared_ptr<DMSContinueSendMgr> localMgr = std::make_shared<DMSContinueSendMgr>();
    localMgr->screenLockedHandler_ = std::make_shared<DMSContinueSendMgr::ScreenLockedHandler>(localMgr);
    MissionStatus status = MakeExtTestStatus();
    DMSContinueSendMgr::ScreenLockedHandler::LastUnfoInfo info;
    info.missionId = status.missionId;
    info.unfoTime = 1000;
    info.status = status;
    localMgr->screenLockedHandler_->SetScreenLockedInfo(info);
    auto strategy = std::make_shared<SendStrategyFocused>(localMgr);
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(status, sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyFocused_WithScreenLockedHandler_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyUnfocused_Execute_ext_001
 * @tc.desc: test SendStrategyUnfocused ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyUnfocused_Execute_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyUnfocused_Execute_ext_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyUnfocused>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType),
        SendStrategyUnfocused::SKIP_UNFOCUSED_TYPE);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyUnfocused_Execute_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyUnfocused_ExpiredWeakPtr_ext_001
 * @tc.desc: test SendStrategyUnfocused ExecuteSendStrategy with expired weak_ptr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyUnfocused_ExpiredWeakPtr_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyUnfocused_ExpiredWeakPtr_ext_001 begin" << std::endl;
    auto expiredMgr = std::make_shared<DMSContinueSendMgr>();
    auto strategy = std::make_shared<SendStrategyUnfocused>(expiredMgr);
    expiredMgr = nullptr;
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyUnfocused_ExpiredWeakPtr_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyDestoryed_Execute_ext_001
 * @tc.desc: test SendStrategyDestoryed ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyDestoryed_Execute_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyDestoryed_Execute_ext_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyDestoryed>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyDestoryed_Execute_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyDestoryed_ExpiredWeakPtr_ext_001
 * @tc.desc: test SendStrategyDestoryed ExecuteSendStrategy with expired weak_ptr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyDestoryed_ExpiredWeakPtr_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyDestoryed_ExpiredWeakPtr_ext_001 begin" << std::endl;
    auto expiredMgr = std::make_shared<DMSContinueSendMgr>();
    auto strategy = std::make_shared<SendStrategyDestoryed>(expiredMgr);
    expiredMgr = nullptr;
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyDestoryed_ExpiredWeakPtr_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyBackground_Execute_ext_001
 * @tc.desc: test SendStrategyBackground ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyBackground_Execute_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyBackground_Execute_ext_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyBackground>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyBackground_Execute_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyBackground_ExpiredWeakPtr_ext_001
 * @tc.desc: test SendStrategyBackground ExecuteSendStrategy with expired weak_ptr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyBackground_ExpiredWeakPtr_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyBackground_ExpiredWeakPtr_ext_001 begin" << std::endl;
    auto expiredMgr = std::make_shared<DMSContinueSendMgr>();
    auto strategy = std::make_shared<SendStrategyBackground>(expiredMgr);
    expiredMgr = nullptr;
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyBackground_ExpiredWeakPtr_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyBackground_ScreenLocked_ext_001
 * @tc.desc: test SendStrategyBackground ExecuteSendStrategy when screen is locked
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyBackground_ScreenLocked_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyBackground_ScreenLocked_ext_001 begin" << std::endl;
    std::shared_ptr<DMSContinueSendMgr> localMgr = std::make_shared<DMSContinueSendMgr>();
    localMgr->screenLockedHandler_ = std::make_shared<DMSContinueSendMgr::ScreenLockedHandler>(localMgr);
    MissionStatus status = MakeExtTestStatus();
    auto strategy = std::make_shared<SendStrategyBackground>(localMgr);
    DmsContinueConditionMgr::GetInstance().SetIsScreenLocked(true);
    ON_CALL(*condMgrMock_, IsScreenLocked()).WillByDefault(Return(true));
    uint8_t sendType = 0;
    int32_t ret = strategy->ExecuteSendStrategy(status, sendType);
    EXPECT_EQ(ret, DMS_PERMISSION_DENIED);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DmsContinueConditionMgr::GetInstance().SetIsScreenLocked(false);
    ON_CALL(*condMgrMock_, IsScreenLocked()).WillByDefault(Return(false));
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyBackground_ScreenLocked_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyBackground_WithScreenLockedHandler_ext_001
 * @tc.desc: test SendStrategyBackground with screenLockedHandler set and screen unlocked
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyBackground_WithScreenLockedHandler_ext_001, TestSize.Level3)
{
    DTEST_LOG << "SendStrategyBackground_WithScreenLockedHandler_ext_001 begin" << std::endl;
    std::shared_ptr<DMSContinueSendMgr> localMgr = std::make_shared<DMSContinueSendMgr>();
    localMgr->screenLockedHandler_ = std::make_shared<DMSContinueSendMgr::ScreenLockedHandler>(localMgr);
    MissionStatus status = MakeExtTestStatus();
    DMSContinueSendMgr::ScreenLockedHandler::LastUnfoInfo info;
    info.missionId = status.missionId;
    info.unfoTime = 1000;
    info.status = status;
    localMgr->screenLockedHandler_->SetScreenLockedInfo(info);
    auto strategy = std::make_shared<SendStrategyBackground>(localMgr);
    DmsContinueConditionMgr::GetInstance().SetIsScreenLocked(false);
    ON_CALL(*condMgrMock_, IsScreenLocked()).WillByDefault(Return(false));
    uint8_t sendType = 0;
    int32_t ret = strategy->ExecuteSendStrategy(status, sendType);
    EXPECT_EQ(ret, ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyBackground_WithScreenLockedHandler_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyActive_Execute_ext_001
 * @tc.desc: test SendStrategyActive ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyActive_Execute_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyActive_Execute_ext_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyActive>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyActive_Execute_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyActive_ExpiredWeakPtr_ext_001
 * @tc.desc: test SendStrategyActive ExecuteSendStrategy with expired weak_ptr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyActive_ExpiredWeakPtr_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyActive_ExpiredWeakPtr_ext_001 begin" << std::endl;
    auto expiredMgr = std::make_shared<DMSContinueSendMgr>();
    auto strategy = std::make_shared<SendStrategyActive>(expiredMgr);
    expiredMgr = nullptr;
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyActive_ExpiredWeakPtr_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyInactive_Execute_ext_001
 * @tc.desc: test SendStrategyInactive ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyInactive_Execute_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyInactive_Execute_ext_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyInactive>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyInactive_Execute_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyInactive_ExpiredWeakPtr_ext_001
 * @tc.desc: test SendStrategyInactive ExecuteSendStrategy with expired weak_ptr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyInactive_ExpiredWeakPtr_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyInactive_ExpiredWeakPtr_ext_001 begin" << std::endl;
    auto expiredMgr = std::make_shared<DMSContinueSendMgr>();
    auto strategy = std::make_shared<SendStrategyInactive>(expiredMgr);
    expiredMgr = nullptr;
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyInactive_ExpiredWeakPtr_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyInactive_MissionIdMismatch_ext_001
 * @tc.desc: test SendStrategyInactive with missionId mismatch on screenLockedHandler
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyInactive_MissionIdMismatch_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyInactive_MissionIdMismatch_ext_001 begin" << std::endl;
    std::shared_ptr<DMSContinueSendMgr> localMgr = std::make_shared<DMSContinueSendMgr>();
    localMgr->screenLockedHandler_ = std::make_shared<DMSContinueSendMgr::ScreenLockedHandler>(localMgr);
    DMSContinueSendMgr::ScreenLockedHandler::LastUnfoInfo info;
    info.missionId = 10;
    info.unfoTime = 1000;
    MissionStatus handlerStatus;
    handlerStatus.missionId = 10;
    info.status = handlerStatus;
    localMgr->screenLockedHandler_->SetScreenLockedInfo(info);
    MissionStatus status = MakeExtTestStatus();
    status.missionId = 99;
    auto strategy = std::make_shared<SendStrategyInactive>(localMgr);
    uint8_t sendType = 0;
    int32_t ret = strategy->ExecuteSendStrategy(status, sendType);
    EXPECT_EQ(ret, ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    EXPECT_EQ(localMgr->screenLockedHandler_->GetMissionId(), 10);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyInactive_MissionIdMismatch_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyInactive_WithMatchingMissionId_ext_001
 * @tc.desc: test SendStrategyInactive with matching missionId on screenLockedHandler
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyInactive_WithMatchingMissionId_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyInactive_WithMatchingMissionId_ext_001 begin" << std::endl;
    std::shared_ptr<DMSContinueSendMgr> localMgr = std::make_shared<DMSContinueSendMgr>();
    localMgr->screenLockedHandler_ = std::make_shared<DMSContinueSendMgr::ScreenLockedHandler>(localMgr);
    MissionStatus status = MakeExtTestStatus();
    status.missionId = 10;
    DMSContinueSendMgr::ScreenLockedHandler::LastUnfoInfo info;
    info.missionId = 10;
    info.unfoTime = 1000;
    info.status = status;
    localMgr->screenLockedHandler_->SetScreenLockedInfo(info);
    auto strategy = std::make_shared<SendStrategyInactive>(localMgr);
    uint8_t sendType = 0;
    int32_t ret = strategy->ExecuteSendStrategy(status, sendType);
    EXPECT_EQ(ret, ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyInactive_WithMatchingMissionId_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyTimeout_Execute_ext_001
 * @tc.desc: test SendStrategyTimeout ExecuteSendStrategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyTimeout_Execute_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyTimeout_Execute_ext_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyTimeout>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyTimeout_Execute_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyTimeout_VariousStatus_ext_001
 * @tc.desc: test SendStrategyTimeout with various MissionStatus configurations
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyTimeout_VariousStatus_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyTimeout_VariousStatus_ext_001 begin" << std::endl;
    SendStrategyTimeout strategy(sendMgr_);
    MissionStatus status1;
    status1.missionId = 0;
    uint8_t sendType1 = 0xFF;
    EXPECT_EQ(strategy.ExecuteSendStrategy(status1, sendType1), ERR_OK);
    EXPECT_EQ(sendType1, BROADCAST_TYPE_DISAPPEAR);

    MissionStatus status2;
    status2.missionId = -1;
    status2.bundleName = "test_bundle";
    uint8_t sendType2 = 0xFF;
    EXPECT_EQ(strategy.ExecuteSendStrategy(status2, sendType2), ERR_OK);
    EXPECT_EQ(sendType2, BROADCAST_TYPE_DISAPPEAR);

    MissionStatus status3;
    status3.missionId = 99999;
    status3.isContinuable = true;
    uint8_t sendType3 = 0xFF;
    EXPECT_EQ(strategy.ExecuteSendStrategy(status3, sendType3), ERR_OK);
    EXPECT_EQ(sendType3, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyTimeout_VariousStatus_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyMMI_Execute_ext_001
 * @tc.desc: test SendStrategyMMI ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyMMI_Execute_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyMMI_Execute_ext_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyMMI>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyMMI_Execute_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyMMI_ExpiredWeakPtr_ext_001
 * @tc.desc: test SendStrategyMMI ExecuteSendStrategy with expired weak_ptr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyMMI_ExpiredWeakPtr_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyMMI_ExpiredWeakPtr_ext_001 begin" << std::endl;
    auto expiredMgr = std::make_shared<DMSContinueSendMgr>();
    auto strategy = std::make_shared<SendStrategyMMI>(expiredMgr);
    expiredMgr = nullptr;
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyMMI_ExpiredWeakPtr_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyContinueSwitchOff_Execute_ext_001
 * @tc.desc: test SendStrategyContinueSwitchOff ExecuteSendStrategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyContinueSwitchOff_Execute_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyContinueSwitchOff_Execute_ext_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyContinueSwitchOff>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyContinueSwitchOff_Execute_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyContinueSwitchOff_VariousStatus_ext_001
 * @tc.desc: test SendStrategyContinueSwitchOff with various MissionStatus configurations
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyContinueSwitchOff_VariousStatus_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyContinueSwitchOff_VariousStatus_ext_001 begin" << std::endl;
    SendStrategyContinueSwitchOff strategy(sendMgr_);
    MissionStatus status1;
    status1.missionId = 0;
    uint8_t sendType1 = 0xFF;
    EXPECT_EQ(strategy.ExecuteSendStrategy(status1, sendType1), ERR_OK);
    EXPECT_EQ(sendType1, BROADCAST_TYPE_DISAPPEAR);

    MissionStatus status2;
    status2.missionId = 12345;
    status2.bundleName = "switch_off_bundle";
    uint8_t sendType2 = 0xFF;
    EXPECT_EQ(strategy.ExecuteSendStrategy(status2, sendType2), ERR_OK);
    EXPECT_EQ(sendType2, BROADCAST_TYPE_DISAPPEAR);

    MissionStatus status3;
    status3.missionId = -100;
    status3.continueState = AAFwk::ContinueState::CONTINUESTATE_INACTIVE;
    uint8_t sendType3 = 0xFF;
    EXPECT_EQ(strategy.ExecuteSendStrategy(status3, sendType3), ERR_OK);
    EXPECT_EQ(sendType3, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyContinueSwitchOff_VariousStatus_ext_001 end" << std::endl;
}

/**
 * @tc.name: AllStrategies_NullptrMgr_ext_001
 * @tc.desc: test Timeout and ContinueSwitchOff strategies work without sendMgr reference
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, AllStrategies_NullptrMgr_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest AllStrategies_NullptrMgr_ext_001 begin" << std::endl;
    auto nullMgr = std::shared_ptr<DMSContinueSendMgr>(nullptr);
    SendStrategyTimeout timeoutStrategy(nullMgr);
    uint8_t sendType1 = 0xFF;
    EXPECT_EQ(timeoutStrategy.ExecuteSendStrategy(MakeExtTestStatus(), sendType1), ERR_OK);
    EXPECT_EQ(sendType1, BROADCAST_TYPE_DISAPPEAR);

    SendStrategyContinueSwitchOff switchOffStrategy(nullMgr);
    uint8_t sendType2 = 0xFF;
    EXPECT_EQ(switchOffStrategy.ExecuteSendStrategy(MakeExtTestStatus(), sendType2), ERR_OK);
    EXPECT_EQ(sendType2, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest AllStrategies_NullptrMgr_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyFocused_NoScreenLockedHandler_ext_001
 * @tc.desc: test SendStrategyFocused when screenLockedHandler is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyFocused_NoScreenLockedHandler_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyFocused_NoScreenLockedHandler_ext_001 begin" << std::endl;
    std::shared_ptr<DMSContinueSendMgr> localMgr = std::make_shared<DMSContinueSendMgr>();
    auto strategy = std::make_shared<SendStrategyFocused>(localMgr);
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    int32_t ret = strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType);
    EXPECT_EQ(ret, ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyFocused_NoScreenLockedHandler_ext_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyBackground_NoScreenLockedHandler_ext_001
 * @tc.desc: test SendStrategyBackground when screenLockedHandler is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, SendStrategyBackground_NoScreenLockedHandler_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyBackground_NoScreenLockedHandler_ext_001 begin" << std::endl;
    std::shared_ptr<DMSContinueSendMgr> localMgr = std::make_shared<DMSContinueSendMgr>();
    auto strategy = std::make_shared<SendStrategyBackground>(localMgr);
    uint8_t sendType = 0;
    int32_t ret = strategy->ExecuteSendStrategy(MakeExtTestStatus(), sendType);
    EXPECT_EQ(ret, ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest SendStrategyBackground_NoScreenLockedHandler_ext_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContext_MultipleStrategies_ext_001
 * @tc.desc: test ContinueSendContext with multiple strategy types in sequence
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyExtTest, ContinueSendContext_MultipleStrategies_ext_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_MultipleStrategies_ext_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyFocused>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);

    context.SetStrategy(std::make_shared<SendStrategyDestoryed>(sendMgr_));
    sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);

    context.SetStrategy(std::make_shared<SendStrategyActive>(sendMgr_));
    sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeExtTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyExtTest ContinueSendContext_MultipleStrategies_ext_001 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
