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

#include "dsched_continue_all_state_test.h"

#include "dsched_continue.h"
#include "dsched_continue_event.h"
#include "dtbschedmgr_log.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const std::string BASEDIR = "/data/service/el1/public/database/DistributedSchedule";
const int32_t WAITTIME = 2000;
}

// DSchedContinueStateMachineSupTest
void DSchedContinueStateMachineSupTest::SetUpTestCase()
{
    mkdir(BASEDIR.c_str(), (S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH));
    int32_t subServiceType = 0;
    int32_t direction = 0;
    sptr<IRemoteObject> callback = nullptr;
    DSchedContinueInfo continueInfo;
    dContinue_ = std::make_shared<DSchedContinue>(subServiceType, direction, callback, continueInfo);
    dContinue_->Init();
    stateMachine_ = std::make_shared<DSchedContinueStateMachine>(dContinue_);
    DTEST_LOG << "DSchedContinueStateMachineSupTest::SetUpTestCase" << std::endl;
}

void DSchedContinueStateMachineSupTest::TearDownTestCase()
{
    (void)remove(BASEDIR.c_str());
    dContinue_ = nullptr;
    stateMachine_ = nullptr;
    DTEST_LOG << "DSchedContinueStateMachineSupTest::TearDownTestCase" << std::endl;
}

void DSchedContinueStateMachineSupTest::TearDown()
{
    usleep(WAITTIME);
    DTEST_LOG << "DSchedContinueStateMachineSupTest::TearDown" << std::endl;
}

void DSchedContinueStateMachineSupTest::SetUp()
{
    DTEST_LOG << "DSchedContinueStateMachineSupTest::SetUp" << std::endl;
}

/**
 * @tc.name: StateMachineExecute_001
 * @tc.desc: test Execute with null event and null currentState
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueStateMachineSupTest, StateMachineExecute_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineExecute_001 begin" << std::endl;
    ASSERT_NE(stateMachine_, nullptr);
    stateMachine_->currentState_ = nullptr;
    EXPECT_EQ(stateMachine_->Execute(AppExecFwk::InnerEvent::Pointer(nullptr, nullptr)), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineExecute_001 end" << std::endl;
}

/**
 * @tc.name: StateMachineUpdateState_001
 * @tc.desc: test UpdateState with all valid state types
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueStateMachineSupTest, StateMachineUpdateState_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineUpdateState_001 begin" << std::endl;
    ASSERT_NE(stateMachine_, nullptr);
    stateMachine_->UpdateState(DSCHED_CONTINUE_SOURCE_START_STATE);
    EXPECT_NE(stateMachine_->currentState_, nullptr);
    stateMachine_->UpdateState(DSCHED_CONTINUE_ABILITY_STATE);
    EXPECT_NE(stateMachine_->currentState_, nullptr);
    stateMachine_->UpdateState(DSCHED_CONTINUE_SINK_START_STATE);
    EXPECT_NE(stateMachine_->currentState_, nullptr);
    stateMachine_->UpdateState(DSCHED_CONTINUE_DATA_STATE);
    EXPECT_NE(stateMachine_->currentState_, nullptr);
    stateMachine_->UpdateState(DSCHED_CONTINUE_SINK_WAIT_END_STATE);
    EXPECT_NE(stateMachine_->currentState_, nullptr);
    stateMachine_->UpdateState(DSCHED_CONTINUE_SINK_END_STATE);
    EXPECT_NE(stateMachine_->currentState_, nullptr);
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineUpdateState_001 end" << std::endl;
}

/**
 * @tc.name: StateMachineUpdateState_002
 * @tc.desc: test UpdateState with invalid state type
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueStateMachineSupTest, StateMachineUpdateState_002, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineUpdateState_002 begin" << std::endl;
    ASSERT_NE(stateMachine_, nullptr);
    stateMachine_->UpdateState(static_cast<DSchedContinueStateType>(-1));
    EXPECT_EQ(stateMachine_->currentState_, nullptr);
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineUpdateState_002 end" << std::endl;
}

/**
 * @tc.name: StateMachineCreateState_001
 * @tc.desc: test CreateState returns correct state for each type
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueStateMachineSupTest, StateMachineCreateState_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineCreateState_001 begin" << std::endl;
    ASSERT_NE(stateMachine_, nullptr);
    EXPECT_TRUE(stateMachine_->CreateState(DSCHED_CONTINUE_SOURCE_START_STATE) != nullptr);
    EXPECT_TRUE(stateMachine_->CreateState(DSCHED_CONTINUE_ABILITY_STATE) != nullptr);
    EXPECT_TRUE(stateMachine_->CreateState(DSCHED_CONTINUE_SOURCE_WAIT_END_STATE) != nullptr);
    EXPECT_TRUE(stateMachine_->CreateState(DSCHED_CONTINUE_SOURCE_END_STATE) != nullptr);
    EXPECT_TRUE(stateMachine_->CreateState(DSCHED_CONTINUE_SINK_START_STATE) != nullptr);
    EXPECT_TRUE(stateMachine_->CreateState(DSCHED_CONTINUE_DATA_STATE) != nullptr);
    EXPECT_TRUE(stateMachine_->CreateState(DSCHED_CONTINUE_SINK_WAIT_END_STATE) != nullptr);
    EXPECT_TRUE(stateMachine_->CreateState(DSCHED_CONTINUE_SINK_END_STATE) != nullptr);
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineCreateState_001 end" << std::endl;
}

/**
 * @tc.name: StateMachineCreateState_002
 * @tc.desc: test CreateState returns nullptr for invalid state type
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueStateMachineSupTest, StateMachineCreateState_002, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineCreateState_002 begin" << std::endl;
    ASSERT_NE(stateMachine_, nullptr);
    EXPECT_TRUE(stateMachine_->CreateState(static_cast<DSchedContinueStateType>(999)) == nullptr);
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineCreateState_002 end" << std::endl;
}

/**
 * @tc.name: StateMachineGetStateType_001
 * @tc.desc: test GetStateType when currentState is nullptr and after update
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueStateMachineSupTest, StateMachineGetStateType_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineGetStateType_001 begin" << std::endl;
    ASSERT_NE(stateMachine_, nullptr);
    stateMachine_->currentState_ = nullptr;
    EXPECT_EQ(stateMachine_->GetStateType(), DSCHED_CONTINUE_SOURCE_START_STATE);
    stateMachine_->UpdateState(DSCHED_CONTINUE_SINK_START_STATE);
    EXPECT_EQ(stateMachine_->GetStateType(), DSCHED_CONTINUE_SINK_START_STATE);
    DTEST_LOG << "DSchedContinueStateMachineSupTest StateMachineGetStateType_001 end" << std::endl;
}

// DSchedContinueSinkStateSupTest
void DSchedContinueSinkStateSupTest::SetUpTestCase()
{
    mkdir(BASEDIR.c_str(), (S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH));
    int32_t subServiceType = 0;
    int32_t direction = 0;
    sptr<IRemoteObject> callback = nullptr;
    DSchedContinueInfo continueInfo;
    dContinue_ = std::make_shared<DSchedContinue>(subServiceType, direction, callback, continueInfo);
    dContinue_->Init();
    auto stateMachine = std::make_shared<DSchedContinueStateMachine>(dContinue_);
    sinkStartState_ = std::make_shared<DSchedContinueSinkStartState>(stateMachine);
    dataState_ = std::make_shared<DSchedContinueDataState>(stateMachine);
    sinkWaitEndState_ = std::make_shared<DSchedContinueSinkWaitEndState>(stateMachine);
    sinkEndState_ = std::make_shared<DSchedContinueSinkEndState>(stateMachine);
    DTEST_LOG << "DSchedContinueSinkStateSupTest::SetUpTestCase" << std::endl;
}

void DSchedContinueSinkStateSupTest::TearDownTestCase()
{
    (void)remove(BASEDIR.c_str());
    dContinue_ = nullptr;
    sinkStartState_ = nullptr;
    dataState_ = nullptr;
    sinkWaitEndState_ = nullptr;
    sinkEndState_ = nullptr;
    DTEST_LOG << "DSchedContinueSinkStateSupTest::TearDownTestCase" << std::endl;
}

void DSchedContinueSinkStateSupTest::TearDown()
{
    usleep(WAITTIME);
    DTEST_LOG << "DSchedContinueSinkStateSupTest::TearDown" << std::endl;
}

void DSchedContinueSinkStateSupTest::SetUp()
{
    DTEST_LOG << "DSchedContinueSinkStateSupTest::SetUp" << std::endl;
}

/**
 * @tc.name: SinkStartState_001
 * @tc.desc: test Execute, GetStateType, DoContinuePullReqTask with null parameters
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueSinkStateSupTest, SinkStartState_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkStartState_001 begin" << std::endl;
    ASSERT_NE(sinkStartState_, nullptr);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(sinkStartState_->Execute(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkStartState_->GetStateType(), DSCHED_CONTINUE_SINK_START_STATE);
    EXPECT_EQ(sinkStartState_->DoContinuePullReqTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkStartState_->DoContinuePullReqTask(dContinue_, nullPtr), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkStartState_001 end" << std::endl;
}

/**
 * @tc.name: SinkStartState_002
 * @tc.desc: test Execute with invalid event id, DoContinueAbilityTask, DoContinueErrorTask
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueSinkStateSupTest, SinkStartState_002, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkStartState_002 begin" << std::endl;
    ASSERT_NE(sinkStartState_, nullptr);
    auto event = new AppExecFwk::InnerEvent();
    event->innerEventId_ = static_cast<uint32_t>(-1);
    auto destructor = [](AppExecFwk::InnerEvent *e) { delete e; };
    EXPECT_EQ(sinkStartState_->Execute(nullptr,
        AppExecFwk::InnerEvent::Pointer(event, destructor)), CONTINUE_STATE_MACHINE_INVALID_STATE);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(sinkStartState_->DoContinueAbilityTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkStartState_->DoContinueAbilityTask(dContinue_, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkStartState_->DoContinueErrorTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkStartState_->DoContinueErrorTask(dContinue_, nullPtr), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkStartState_002 end" << std::endl;
}

/**
 * @tc.name: SinkStartState_003
 * @tc.desc: test DoContinueEndTask with null parameters and valid event data
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueSinkStateSupTest, SinkStartState_003, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkStartState_003 begin" << std::endl;
    ASSERT_NE(sinkStartState_, nullptr);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(sinkStartState_->DoContinueEndTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkStartState_->DoContinueEndTask(dContinue_, nullPtr), INVALID_PARAMETERS_ERR);
    auto data = std::make_shared<int32_t>(1);
    auto event = AppExecFwk::InnerEvent::Get(DSCHED_CONTINUE_END_EVENT, data, 0);
    EXPECT_NE(sinkStartState_->DoContinueEndTask(dContinue_, event), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkStartState_003 end" << std::endl;
}

/**
 * @tc.name: DataState_001
 * @tc.desc: test Execute, GetStateType, DoContinueDataTask with null parameters
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueSinkStateSupTest, DataState_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueSinkStateSupTest DataState_001 begin" << std::endl;
    ASSERT_NE(dataState_, nullptr);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(dataState_->Execute(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(dataState_->GetStateType(), DSCHED_CONTINUE_DATA_STATE);
    EXPECT_EQ(dataState_->DoContinueDataTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(dataState_->DoContinueDataTask(dContinue_, nullPtr), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedContinueSinkStateSupTest DataState_001 end" << std::endl;
}

/**
 * @tc.name: DataState_002
 * @tc.desc: test DoContinueErrorTask and DoContinueEndTask with null and valid data
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueSinkStateSupTest, DataState_002, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueSinkStateSupTest DataState_002 begin" << std::endl;
    ASSERT_NE(dataState_, nullptr);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(dataState_->DoContinueErrorTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(dataState_->DoContinueErrorTask(dContinue_, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(dataState_->DoContinueEndTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(dataState_->DoContinueEndTask(dContinue_, nullPtr), INVALID_PARAMETERS_ERR);
    auto data = std::make_shared<int32_t>(1);
    auto errEvent = AppExecFwk::InnerEvent::Get(DSCHED_CONTINUE_END_EVENT, data, 0);
    EXPECT_NE(dataState_->DoContinueErrorTask(dContinue_, errEvent), INVALID_PARAMETERS_ERR);
    auto endEvent = AppExecFwk::InnerEvent::Get(DSCHED_CONTINUE_COMPLETE_EVENT, data, 0);
    EXPECT_NE(dataState_->DoContinueEndTask(dContinue_, endEvent), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedContinueSinkStateSupTest DataState_002 end" << std::endl;
}

/**
 * @tc.name: SinkWaitEndState_001
 * @tc.desc: test Execute, GetStateType, DoNotifyCompleteTask and DoContinueEndTask
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueSinkStateSupTest, SinkWaitEndState_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkWaitEndState_001 begin" << std::endl;
    ASSERT_NE(sinkWaitEndState_, nullptr);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(sinkWaitEndState_->Execute(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkWaitEndState_->GetStateType(), DSCHED_CONTINUE_SINK_WAIT_END_STATE);
    EXPECT_EQ(sinkWaitEndState_->DoNotifyCompleteTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkWaitEndState_->DoNotifyCompleteTask(dContinue_, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkWaitEndState_->DoContinueEndTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkWaitEndState_->DoContinueEndTask(dContinue_, nullPtr), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkWaitEndState_001 end" << std::endl;
}

/**
 * @tc.name: SinkWaitEndState_002
 * @tc.desc: test DoNotifyCompleteTask and DoContinueEndTask with valid event data
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueSinkStateSupTest, SinkWaitEndState_002, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkWaitEndState_002 begin" << std::endl;
    ASSERT_NE(sinkWaitEndState_, nullptr);
    auto data = std::make_shared<int32_t>(1);
    auto completeEvent = AppExecFwk::InnerEvent::Get(DSCHED_CONTINUE_COMPLETE_EVENT, data, 0);
    EXPECT_NE(sinkWaitEndState_->DoNotifyCompleteTask(dContinue_, completeEvent), INVALID_PARAMETERS_ERR);
    auto endEvent = AppExecFwk::InnerEvent::Get(DSCHED_CONTINUE_END_EVENT, data, 0);
    EXPECT_NE(sinkWaitEndState_->DoContinueEndTask(dContinue_, endEvent), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkWaitEndState_002 end" << std::endl;
}

/**
 * @tc.name: SinkEndState_001
 * @tc.desc: test Execute, GetStateType, DoContinueEndTask with null parameters
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueSinkStateSupTest, SinkEndState_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkEndState_001 begin" << std::endl;
    ASSERT_NE(sinkEndState_, nullptr);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(sinkEndState_->Execute(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkEndState_->GetStateType(), DSCHED_CONTINUE_SINK_END_STATE);
    EXPECT_EQ(sinkEndState_->DoContinueEndTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkEndState_->DoContinueEndTask(dContinue_, nullPtr), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkEndState_001 end" << std::endl;
}

/**
 * @tc.name: SinkEndState_002
 * @tc.desc: test Execute with invalid event id and DoContinueEndTask with valid data
 * @tc.type: FUNC
 */
HWTEST_F(DSchedContinueSinkStateSupTest, SinkEndState_002, TestSize.Level3)
{
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkEndState_002 begin" << std::endl;
    ASSERT_NE(sinkEndState_, nullptr);
    auto event = new AppExecFwk::InnerEvent();
    event->innerEventId_ = static_cast<uint32_t>(-1);
    auto destructor = [](AppExecFwk::InnerEvent *e) { delete e; };
    EXPECT_EQ(sinkEndState_->Execute(nullptr,
        AppExecFwk::InnerEvent::Pointer(event, destructor)), CONTINUE_STATE_MACHINE_INVALID_STATE);
    auto data = std::make_shared<int32_t>(1);
    auto endEvent = AppExecFwk::InnerEvent::Get(DSCHED_CONTINUE_END_EVENT, data, 0);
    EXPECT_NE(sinkEndState_->DoContinueEndTask(dContinue_, endEvent), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedContinueSinkStateSupTest SinkEndState_002 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
