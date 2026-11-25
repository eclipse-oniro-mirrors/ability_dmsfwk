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

#ifndef DSCHED_COLLAB_ALL_STATE_TEST_H
#define DSCHED_COLLAB_ALL_STATE_TEST_H

#include "gtest/gtest.h"

#include "dsched_collab_state_machine.h"
#include "dsched_collab_source_get_peer_version_state.h"
#include "dsched_collab_source_start_state.h"
#include "dsched_collab_source_wait_result_state.h"
#include "dsched_collab_source_wait_end_state.h"
#include "dsched_collab_sink_get_version_state.h"
#include "dsched_collab_sink_start_state.h"
#include "dsched_collab_sink_connect_state.h"
#include "dsched_collab_sink_wait_end_state.h"

namespace OHOS {
namespace DistributedSchedule {

class DSchedCollabStateMachineSupTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

class CollabStateSupTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
    static inline std::shared_ptr<DSchedCollab> dCollab_ = nullptr;
    static inline std::shared_ptr<DSchedCollabStateMachine> stateMachine_ = nullptr;
    static inline std::shared_ptr<CollabSrcGetPeerVersionState> srcGetPeerVersionState_ = nullptr;
    static inline std::shared_ptr<CollabSrcStartState> srcStartState_ = nullptr;
    static inline std::shared_ptr<CollabSrcWaitResultState> srcWaitResultState_ = nullptr;
    static inline std::shared_ptr<CollabSinkGetVersionState> sinkGetVersionState_ = nullptr;
    static inline std::shared_ptr<CollabSinkStartState> sinkStartState_ = nullptr;
    static inline std::shared_ptr<CollabSinkConnectState> sinkConnectState_ = nullptr;
    static inline std::shared_ptr<CollabSinkWaitEndState> sinkWaitEndState_ = nullptr;
};
} // namespace DistributedSchedule
} // namespace OHOS
#endif // DSCHED_COLLAB_ALL_STATE_TEST_H
