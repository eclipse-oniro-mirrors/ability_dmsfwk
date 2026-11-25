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

#include "dsched_collab_all_state_test.h"

#include "dsched_collab.h"
#include "dsched_collab_event.h"
#include "dtbschedmgr_log.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const int32_t WAITTIME = 2000;
}

void DSchedCollabStateMachineSupTest::SetUpTestCase()
{
    DTEST_LOG << "DSchedCollabStateMachineSupTest::SetUpTestCase" << std::endl;
}

void DSchedCollabStateMachineSupTest::TearDownTestCase()
{
    DTEST_LOG << "DSchedCollabStateMachineSupTest::TearDownTestCase" << std::endl;
}

void DSchedCollabStateMachineSupTest::TearDown()
{
    DTEST_LOG << "DSchedCollabStateMachineSupTest::TearDown" << std::endl;
}

void DSchedCollabStateMachineSupTest::SetUp()
{
    DTEST_LOG << "DSchedCollabStateMachineSupTest::SetUp" << std::endl;
}

static std::shared_ptr<DSchedCollabStateMachine> CreateMachine()
{
    // CreateState/UpdateState do not depend on the event handler built by Init(),
    // and a second Init() in the UT process waits on eventCon_ forever.
    std::string collabToken;
    DSchedCollabInfo info;
    std::shared_ptr<DSchedCollab> dCollab = std::make_shared<DSchedCollab>(collabToken, info);
    return std::make_shared<DSchedCollabStateMachine>(dCollab);
}

/**
 * @tc.name: StateMachineCreateState_001
 * @tc.desc: test CreateState for all source and sink state types
 * @tc.type: FUNC
 */
HWTEST_F(DSchedCollabStateMachineSupTest, StateMachineCreateState_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedCollabStateMachineSupTest StateMachineCreateState_001 begin" << std::endl;
    auto machine = CreateMachine();
    EXPECT_TRUE(machine->CreateState(SOURCE_GET_PEER_VERSION_STATE) != nullptr);
    EXPECT_TRUE(machine->CreateState(SOURCE_START_STATE) != nullptr);
    EXPECT_TRUE(machine->CreateState(SOURCE_WAIT_RESULT_STATE) != nullptr);
    EXPECT_TRUE(machine->CreateState(SOURCE_WAIT_END_STATE) != nullptr);
    EXPECT_TRUE(machine->CreateState(SINK_GET_VERSION_STATE) != nullptr);
    EXPECT_TRUE(machine->CreateState(SINK_START_STATE) != nullptr);
    EXPECT_TRUE(machine->CreateState(SINK_CONNECT_STATE) != nullptr);
    EXPECT_TRUE(machine->CreateState(SINK_WAIT_END_STATE) != nullptr);
    DTEST_LOG << "DSchedCollabStateMachineSupTest StateMachineCreateState_001 end" << std::endl;
}

/**
 * @tc.name: StateMachineCreateState_002
 * @tc.desc: test CreateState for invalid state type returns nullptr
 * @tc.type: FUNC
 */
HWTEST_F(DSchedCollabStateMachineSupTest, StateMachineCreateState_002, TestSize.Level3)
{
    DTEST_LOG << "DSchedCollabStateMachineSupTest StateMachineCreateState_002 begin" << std::endl;
    auto machine = CreateMachine();
    EXPECT_TRUE(machine->CreateState(static_cast<CollabStateType>(999)) == nullptr);
    DTEST_LOG << "DSchedCollabStateMachineSupTest StateMachineCreateState_002 end" << std::endl;
}

/**
 * @tc.name: StateMachineUpdateState_001
 * @tc.desc: test UpdateState transitions through all states
 * @tc.type: FUNC
 */
HWTEST_F(DSchedCollabStateMachineSupTest, StateMachineUpdateState_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedCollabStateMachineSupTest StateMachineUpdateState_001 begin" << std::endl;
    auto machine = CreateMachine();
    machine->UpdateState(SOURCE_GET_PEER_VERSION_STATE);
    EXPECT_NE(machine->currentState_, nullptr);
    machine->UpdateState(SOURCE_START_STATE);
    EXPECT_NE(machine->currentState_, nullptr);
    machine->UpdateState(SOURCE_WAIT_RESULT_STATE);
    EXPECT_NE(machine->currentState_, nullptr);
    machine->UpdateState(SINK_GET_VERSION_STATE);
    EXPECT_NE(machine->currentState_, nullptr);
    machine->UpdateState(SINK_CONNECT_STATE);
    EXPECT_NE(machine->currentState_, nullptr);
    machine->UpdateState(SINK_WAIT_END_STATE);
    EXPECT_NE(machine->currentState_, nullptr);
    DTEST_LOG << "DSchedCollabStateMachineSupTest StateMachineUpdateState_001 end" << std::endl;
}

/**
 * @tc.name: StateMachineGetStateType_001
 * @tc.desc: test GetStateType when currentState is nullptr and after update
 * @tc.type: FUNC
 */
HWTEST_F(DSchedCollabStateMachineSupTest, StateMachineGetStateType_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedCollabStateMachineSupTest StateMachineGetStateType_001 begin" << std::endl;
    auto machine = CreateMachine();
    machine->currentState_ = nullptr;
    EXPECT_EQ(machine->GetStateType(), SOURCE_START_STATE);
    machine->UpdateState(SINK_CONNECT_STATE);
    EXPECT_EQ(machine->GetStateType(), SINK_CONNECT_STATE);
    DTEST_LOG << "DSchedCollabStateMachineSupTest StateMachineGetStateType_001 end" << std::endl;
}

/**
 * @tc.name: StateMachineExecute_001
 * @tc.desc: test Execute with null dCollab and null currentState
 * @tc.type: FUNC
 */
HWTEST_F(DSchedCollabStateMachineSupTest, StateMachineExecute_001, TestSize.Level3)
{
    DTEST_LOG << "DSchedCollabStateMachineSupTest StateMachineExecute_001 begin" << std::endl;
    auto machine = std::make_shared<DSchedCollabStateMachine>(nullptr);
    machine->currentState_ = nullptr;
    EXPECT_EQ(machine->Execute(AppExecFwk::InnerEvent::Pointer(nullptr, nullptr)), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "DSchedCollabStateMachineSupTest StateMachineExecute_001 end" << std::endl;
}

// CollabStateSupTest
void CollabStateSupTest::SetUpTestCase()
{
    DTEST_LOG << "CollabStateSupTest::SetUpTestCase" << std::endl;
    std::string collabToken;
    DSchedCollabInfo info;
    dCollab_ = std::make_shared<DSchedCollab>(collabToken, info);
    // Same as CreateMachine: the tested state methods do not depend on the event handler.
    stateMachine_ = std::make_shared<DSchedCollabStateMachine>(dCollab_);
    srcGetPeerVersionState_ = std::make_shared<CollabSrcGetPeerVersionState>(stateMachine_);
    srcStartState_ = std::make_shared<CollabSrcStartState>(stateMachine_);
    srcWaitResultState_ = std::make_shared<CollabSrcWaitResultState>(stateMachine_);
    sinkGetVersionState_ = std::make_shared<CollabSinkGetVersionState>(stateMachine_);
    sinkStartState_ = std::make_shared<CollabSinkStartState>(stateMachine_);
    sinkConnectState_ = std::make_shared<CollabSinkConnectState>(stateMachine_);
    sinkWaitEndState_ = std::make_shared<CollabSinkWaitEndState>(stateMachine_);
    usleep(WAITTIME);
}

void CollabStateSupTest::TearDownTestCase()
{
    DTEST_LOG << "CollabStateSupTest::TearDownTestCase" << std::endl;
}

void CollabStateSupTest::TearDown()
{
    usleep(WAITTIME);
    DTEST_LOG << "CollabStateSupTest::TearDown" << std::endl;
}

void CollabStateSupTest::SetUp()
{
    DTEST_LOG << "CollabStateSupTest::SetUp" << std::endl;
}

/**
 * @tc.name: SrcGetPeerVersionState_001
 * @tc.desc: test Execute with nullptr event and invalid event id
 * @tc.type: FUNC
 */
HWTEST_F(CollabStateSupTest, SrcGetPeerVersionState_001, TestSize.Level3)
{
    DTEST_LOG << "CollabStateSupTest SrcGetPeerVersionState_001 begin" << std::endl;
    ASSERT_NE(srcGetPeerVersionState_, nullptr);
    EXPECT_EQ(srcGetPeerVersionState_->Execute(nullptr,
        AppExecFwk::InnerEvent::Pointer(nullptr, nullptr)), INVALID_PARAMETERS_ERR);
    auto event = AppExecFwk::InnerEvent::Get(static_cast<DSchedCollabEventType>(-1));
    event->innerEventId_ = static_cast<uint32_t>(-1);
    EXPECT_EQ(srcGetPeerVersionState_->Execute(nullptr, event), COLLAB_STATE_MACHINE_INVALID_STATE);
    EXPECT_EQ(srcGetPeerVersionState_->GetStateType(), SOURCE_GET_PEER_VERSION_STATE);
    DTEST_LOG << "CollabStateSupTest SrcGetPeerVersionState_001 end" << std::endl;
}

/**
 * @tc.name: SrcGetPeerVersionState_002
 * @tc.desc: test DoSrcGetPeerVersionTask and DoSrcGetVersionTask with null dCollab
 * @tc.type: FUNC
 */
HWTEST_F(CollabStateSupTest, SrcGetPeerVersionState_002, TestSize.Level3)
{
    DTEST_LOG << "CollabStateSupTest SrcGetPeerVersionState_002 begin" << std::endl;
    ASSERT_NE(srcGetPeerVersionState_, nullptr);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(srcGetPeerVersionState_->DoSrcGetPeerVersionTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(srcGetPeerVersionState_->DoSrcGetVersionTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "CollabStateSupTest SrcGetPeerVersionState_002 end" << std::endl;
}

/**
 * @tc.name: SrcGetPeerVersionState_003
 * @tc.desc: test DoSrcGetPeerVersionError with null dCollab and null shared object
 * @tc.type: FUNC
 */
HWTEST_F(CollabStateSupTest, SrcGetPeerVersionState_003, TestSize.Level3)
{
    DTEST_LOG << "CollabStateSupTest SrcGetPeerVersionState_003 begin" << std::endl;
    ASSERT_NE(srcGetPeerVersionState_, nullptr);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(srcGetPeerVersionState_->DoSrcGetPeerVersionError(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(srcGetPeerVersionState_->DoSrcGetPeerVersionError(dCollab_, nullPtr), INVALID_PARAMETERS_ERR);
    auto event = AppExecFwk::InnerEvent::Get(ERR_END_EVENT);
    EXPECT_EQ(srcGetPeerVersionState_->DoSrcGetPeerVersionError(dCollab_, event), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "CollabStateSupTest SrcGetPeerVersionState_003 end" << std::endl;
}

/**
 * @tc.name: SrcStartState_001
 * @tc.desc: test Execute, GetStateType, DoSrcStartTask with null dCollab
 * @tc.type: FUNC
 */
HWTEST_F(CollabStateSupTest, SrcStartState_001, TestSize.Level3)
{
    DTEST_LOG << "CollabStateSupTest SrcStartState_001 begin" << std::endl;
    ASSERT_NE(srcStartState_, nullptr);
    EXPECT_EQ(srcStartState_->Execute(nullptr,
        AppExecFwk::InnerEvent::Pointer(nullptr, nullptr)), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(srcStartState_->GetStateType(), SOURCE_START_STATE);
    EXPECT_EQ(srcStartState_->DoSrcStartTask(nullptr,
        AppExecFwk::InnerEvent::Pointer(nullptr, nullptr)), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "CollabStateSupTest SrcStartState_001 end" << std::endl;
}

/**
 * @tc.name: SrcStartState_002
 * @tc.desc: test DoSrcStartError with null dCollab and null shared object
 * @tc.type: FUNC
 */
HWTEST_F(CollabStateSupTest, SrcStartState_002, TestSize.Level3)
{
    DTEST_LOG << "CollabStateSupTest SrcStartState_002 begin" << std::endl;
    ASSERT_NE(srcStartState_, nullptr);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(srcStartState_->DoSrcStartError(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(srcStartState_->DoSrcStartError(dCollab_, nullPtr), INVALID_PARAMETERS_ERR);
    auto event = AppExecFwk::InnerEvent::Get(ERR_END_EVENT);
    EXPECT_EQ(srcStartState_->DoSrcStartError(dCollab_, event), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "CollabStateSupTest SrcStartState_002 end" << std::endl;
}

/**
 * @tc.name: SrcWaitResultState_001
 * @tc.desc: test Execute, GetStateType, DoSrcResultNotifyTask with null parameters
 * @tc.type: FUNC
 */
HWTEST_F(CollabStateSupTest, SrcWaitResultState_001, TestSize.Level3)
{
    DTEST_LOG << "CollabStateSupTest SrcWaitResultState_001 begin" << std::endl;
    ASSERT_NE(srcWaitResultState_, nullptr);
    EXPECT_EQ(srcWaitResultState_->Execute(nullptr,
        AppExecFwk::InnerEvent::Pointer(nullptr, nullptr)), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(srcWaitResultState_->GetStateType(), SOURCE_WAIT_RESULT_STATE);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(srcWaitResultState_->DoSrcResultNotifyTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(srcWaitResultState_->DoSrcResultNotifyTask(dCollab_, nullPtr), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "CollabStateSupTest SrcWaitResultState_001 end" << std::endl;
}

/**
 * @tc.name: SrcWaitResultState_002
 * @tc.desc: test DoAbilityRejectTask and DoSrcWaitResultError with null shared object
 * @tc.type: FUNC
 */
HWTEST_F(CollabStateSupTest, SrcWaitResultState_002, TestSize.Level3)
{
    DTEST_LOG << "CollabStateSupTest SrcWaitResultState_002 begin" << std::endl;
    ASSERT_NE(srcWaitResultState_, nullptr);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(srcWaitResultState_->DoAbilityRejectTask(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(srcWaitResultState_->DoAbilityRejectTask(dCollab_, nullPtr), INVALID_PARAMETERS_ERR);
    auto rejectEvent = AppExecFwk::InnerEvent::Get(ABILITY_REJECT_EVENT);
    EXPECT_EQ(srcWaitResultState_->DoAbilityRejectTask(dCollab_, rejectEvent), INVALID_PARAMETERS_ERR);
    auto errEvent = AppExecFwk::InnerEvent::Get(ERR_END_EVENT);
    EXPECT_EQ(srcWaitResultState_->DoSrcWaitResultError(dCollab_, errEvent), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "CollabStateSupTest SrcWaitResultState_002 end" << std::endl;
}

/**
 * @tc.name: SinkGetVersionState_001
 * @tc.desc: test Execute, GetStateType, DoSinkGetVersion with null dCollab
 * @tc.type: FUNC
 */
HWTEST_F(CollabStateSupTest, SinkGetVersionState_001, TestSize.Level3)
{
    DTEST_LOG << "CollabStateSupTest SinkGetVersionState_001 begin" << std::endl;
    ASSERT_NE(sinkGetVersionState_, nullptr);
    EXPECT_EQ(sinkGetVersionState_->Execute(nullptr,
        AppExecFwk::InnerEvent::Pointer(nullptr, nullptr)), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkGetVersionState_->GetStateType(), SINK_GET_VERSION_STATE);
    EXPECT_EQ(sinkGetVersionState_->DoSinkGetVersion(nullptr,
        AppExecFwk::InnerEvent::Pointer(nullptr, nullptr)), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "CollabStateSupTest SinkGetVersionState_001 end" << std::endl;
}

/**
 * @tc.name: SinkStartState_001
 * @tc.desc: test Execute, GetStateType, DoStartAbility with null shared object
 * @tc.type: FUNC
 */
HWTEST_F(CollabStateSupTest, SinkStartState_001, TestSize.Level3)
{
    DTEST_LOG << "CollabStateSupTest SinkStartState_001 begin" << std::endl;
    ASSERT_NE(sinkStartState_, nullptr);
    EXPECT_EQ(sinkStartState_->Execute(nullptr,
        AppExecFwk::InnerEvent::Pointer(nullptr, nullptr)), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkStartState_->GetStateType(), SINK_START_STATE);
    auto nullPtr = AppExecFwk::InnerEvent::Pointer(nullptr, nullptr);
    EXPECT_EQ(sinkStartState_->DoStartAbility(nullptr, nullPtr), INVALID_PARAMETERS_ERR);
    EXPECT_EQ(sinkStartState_->DoStartAbility(dCollab_, nullPtr), INVALID_PARAMETERS_ERR);
    auto event = AppExecFwk::InnerEvent::Get(START_ABILITY_EVENT);
    EXPECT_EQ(sinkStartState_->DoStartAbility(dCollab_, event), INVALID_PARAMETERS_ERR);
    DTEST_LOG << "CollabStateSupTest SinkStartState_001 end" << std::endl;
}

} // namespace DistributedSchedule
} // namespace OHOS
