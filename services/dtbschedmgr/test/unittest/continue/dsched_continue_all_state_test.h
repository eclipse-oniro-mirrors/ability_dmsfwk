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

#ifndef DSCHED_CONTINUE_ALL_STATE_TEST_H
#define DSCHED_CONTINUE_ALL_STATE_TEST_H

#include "gtest/gtest.h"

#include "dsched_continue_state_machine.h"
#include "dsched_continue_sink_start_state.h"
#include "dsched_continue_data_state.h"
#include "dsched_continue_sink_wait_end_state.h"
#include "dsched_continue_sink_end_state.h"

namespace OHOS {
namespace DistributedSchedule {

class DSchedContinueStateMachineSupTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
    static inline std::shared_ptr<DSchedContinue> dContinue_ = nullptr;
    static inline std::shared_ptr<DSchedContinueStateMachine> stateMachine_ = nullptr;
};

class DSchedContinueSinkStateSupTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
    static inline std::shared_ptr<DSchedContinue> dContinue_ = nullptr;
    static inline std::shared_ptr<DSchedContinueSinkStartState> sinkStartState_ = nullptr;
    static inline std::shared_ptr<DSchedContinueDataState> dataState_ = nullptr;
    static inline std::shared_ptr<DSchedContinueSinkWaitEndState> sinkWaitEndState_ = nullptr;
    static inline std::shared_ptr<DSchedContinueSinkEndState> sinkEndState_ = nullptr;
};
} // namespace DistributedSchedule
} // namespace OHOS
#endif // DSCHED_CONTINUE_ALL_STATE_TEST_H
