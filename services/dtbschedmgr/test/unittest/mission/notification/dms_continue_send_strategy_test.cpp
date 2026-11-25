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

#include "dms_continue_send_strategy_test.h"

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

void ContinueSendStrategyTest::SetUpTestCase()
{
    DTEST_LOG << "ContinueSendStrategyTest::SetUpTestCase" << std::endl;
    // DmsContinueConditionMgr is mocked in this test binary; the mock must be set up
    // before any case reaches IsScreenLocked().
    condMgrMock_ = std::make_shared<NiceMock<DmsContinueConditionMgrMock>>();
    IDmsContinueConditionMgr::conditionMgrMock = condMgrMock_;
    ON_CALL(*condMgrMock_, IsScreenLocked()).WillByDefault(Return(false));
    ON_CALL(*condMgrMock_, CheckSystemSendCondition(_)).WillByDefault(Return(false));
    ON_CALL(*condMgrMock_, CheckMissionSendCondition(_, _)).WillByDefault(Return(false));
    sendMgr_ = std::make_shared<DMSContinueSendMgr>();
    ASSERT_NE(sendMgr_, nullptr);
    sendMgr_->Init(DEFAULT_USER_ID);
}

void ContinueSendStrategyTest::TearDownTestCase()
{
    DTEST_LOG << "ContinueSendStrategyTest::TearDownTestCase" << std::endl;
    if (sendMgr_ != nullptr) {
        sendMgr_->UnInit();
        sendMgr_ = nullptr;
    }
    IDmsContinueConditionMgr::conditionMgrMock = nullptr;
    condMgrMock_ = nullptr;
}

void ContinueSendStrategyTest::SetUp()
{
    DTEST_LOG << "ContinueSendStrategyTest::SetUp" << std::endl;
}

void ContinueSendStrategyTest::TearDown()
{
    usleep(WAITTIME);
    DTEST_LOG << "ContinueSendStrategyTest::TearDown" << std::endl;
}

static MissionStatus MakeTestStatus()
{
    return { DEFAULT_USER_ID, TEST_MISSION_ID, "bundle", "module", "ability", false, 0, false,
        AAFwk::ContinueState::CONTINUESTATE_ACTIVE };
}

/**
 * @tc.name: ContinueSendContextSetStrategy_001
 * @tc.desc: test SetStrategy and ExecuteSendStrategy with null strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, ContinueSendContextSetStrategy_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest ContinueSendContextSetStrategy_001 begin" << std::endl;
    ContinueSendContext context;
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyTest ContinueSendContextSetStrategy_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContextExecuteSendStrategy_001
 * @tc.desc: test ExecuteSendStrategy via context with Focused strategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, ContinueSendContextExecuteSendStrategy_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest ContinueSendContextExecuteSendStrategy_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyFocused>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyTest ContinueSendContextExecuteSendStrategy_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyFocusedExecute_001
 * @tc.desc: test SendStrategyFocused ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, SendStrategyFocusedExecute_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyFocusedExecute_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyFocused>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyFocusedExecute_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyFocusedExecute_002
 * @tc.desc: test SendStrategyFocused ExecuteSendStrategy with expired sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, SendStrategyFocusedExecute_002, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyFocusedExecute_002 begin" << std::endl;
    // An expired weak_ptr is equivalent to a destroyed mgr for this case; skip Init/UnInit.
    auto expiredMgr = std::make_shared<DMSContinueSendMgr>();
    auto strategy = std::make_shared<SendStrategyFocused>(expiredMgr);
    expiredMgr = nullptr;
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_NULL_OBJECT);
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyFocusedExecute_002 end" << std::endl;
}

/**
 * @tc.name: SendStrategyUnfocusedExecute_001
 * @tc.desc: test SendStrategyUnfocused ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, SendStrategyUnfocusedExecute_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyUnfocusedExecute_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyUnfocused>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeTestStatus(), sendType), -1);
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyUnfocusedExecute_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyBackgroundExecute_001
 * @tc.desc: test SendStrategyBackground ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, SendStrategyBackgroundExecute_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyBackgroundExecute_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyBackground>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    strategy->ExecuteSendStrategy(MakeTestStatus(), sendType);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyBackgroundExecute_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyDestoryedExecute_001
 * @tc.desc: test SendStrategyDestoryed ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, SendStrategyDestoryedExecute_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyDestoryedExecute_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyDestoryed>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyDestoryedExecute_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyActiveExecute_001
 * @tc.desc: test SendStrategyActive ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, SendStrategyActiveExecute_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyActiveExecute_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyActive>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyActiveExecute_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyInactiveExecute_001
 * @tc.desc: test SendStrategyInactive ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, SendStrategyInactiveExecute_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyInactiveExecute_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyInactive>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyInactiveExecute_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyTimeoutExecute_001
 * @tc.desc: test SendStrategyTimeout ExecuteSendStrategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, SendStrategyTimeoutExecute_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyTimeoutExecute_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyTimeout>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyTimeoutExecute_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyMMIExecute_001
 * @tc.desc: test SendStrategyMMI ExecuteSendStrategy with valid sendMgr
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, SendStrategyMMIExecute_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyMMIExecute_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyMMI>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_DISAPPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_APPEAR);
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyMMIExecute_001 end" << std::endl;
}

/**
 * @tc.name: SendStrategyContinueSwitchOffExecute_001
 * @tc.desc: test SendStrategyContinueSwitchOff ExecuteSendStrategy
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, SendStrategyContinueSwitchOffExecute_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyContinueSwitchOffExecute_001 begin" << std::endl;
    auto strategy = std::make_shared<SendStrategyContinueSwitchOff>(sendMgr_);
    ASSERT_NE(strategy, nullptr);
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(strategy->ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyTest SendStrategyContinueSwitchOffExecute_001 end" << std::endl;
}

/**
 * @tc.name: ContinueSendContextExecuteAllStrategies_001
 * @tc.desc: test ContinueSendContext with Timeout and ContinueSwitchOff strategies
 * @tc.type: FUNC
 */
HWTEST_F(ContinueSendStrategyTest, ContinueSendContextExecuteAllStrategies_001, TestSize.Level3)
{
    DTEST_LOG << "ContinueSendStrategyTest ContinueSendContextExecuteAllStrategies_001 begin" << std::endl;
    ContinueSendContext context;
    context.SetStrategy(std::make_shared<SendStrategyTimeout>(sendMgr_));
    uint8_t sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    context.SetStrategy(std::make_shared<SendStrategyContinueSwitchOff>(sendMgr_));
    sendType = BROADCAST_TYPE_APPEAR;
    EXPECT_EQ(context.ExecuteSendStrategy(MakeTestStatus(), sendType), ERR_OK);
    EXPECT_EQ(sendType, BROADCAST_TYPE_DISAPPEAR);
    DTEST_LOG << "ContinueSendStrategyTest ContinueSendContextExecuteAllStrategies_001 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
