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

#include "distributed_sched_memory_utils_test.h"

#include <climits>
#include <string>

#include "dtbschedmgr_log.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const int32_t WAITTIME = 2000;
}

void DistributedSchedMemoryUtilsTest::SetUpTestCase()
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest::SetUpTestCase" << std::endl;
}

void DistributedSchedMemoryUtilsTest::TearDownTestCase()
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest::TearDownTestCase" << std::endl;
}

void DistributedSchedMemoryUtilsTest::SetUp()
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest::SetUp" << std::endl;
}

void DistributedSchedMemoryUtilsTest::TearDown()
{
    usleep(WAITTIME);
    DTEST_LOG << "DistributedSchedMemoryUtilsTest::TearDown" << std::endl;
}

/**
 * @tc.name: GetInstance_001
 * @tc.desc: test GetInstance returns the same singleton instance
 * @tc.type: FUNC
 */
HWTEST_F(DistributedSchedMemoryUtilsTest, GetInstance_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest GetInstance_001 begin" << std::endl;
    DistributedSchedMemoryUtils& instance1 = DistributedSchedMemoryUtils::GetInstance();
    DistributedSchedMemoryUtils& instance2 = DistributedSchedMemoryUtils::GetInstance();
    EXPECT_EQ(&instance1, &instance2);
    DTEST_LOG << "DistributedSchedMemoryUtilsTest GetInstance_001 end" << std::endl;
}


/**
 * @tc.name: ReclaimNow_001
 * @tc.desc: test ReclaimNow does not crash when called normally
 * @tc.type: FUNC
 */
HWTEST_F(DistributedSchedMemoryUtilsTest, ReclaimNow_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest ReclaimNow_001 begin" << std::endl;
    DistributedSchedMemoryUtils& instance = DistributedSchedMemoryUtils::GetInstance();
    EXPECT_NO_FATAL_FAILURE(instance.ReclaimNow());
    DTEST_LOG << "DistributedSchedMemoryUtilsTest ReclaimNow_001 end" << std::endl;
}


/**
 * @tc.name: WriteToProcFile_001
 * @tc.desc: test WriteToProcFile with empty path returns early
 * @tc.type: FUNC
 */
HWTEST_F(DistributedSchedMemoryUtilsTest, WriteToProcFile_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest WriteToProcFile_001 begin" << std::endl;
    DistributedSchedMemoryUtils& instance = DistributedSchedMemoryUtils::GetInstance();
    std::string emptyPath = "";
    std::string content = "file";
    EXPECT_NO_FATAL_FAILURE(instance.WriteToProcFile(emptyPath, content));
    DTEST_LOG << "DistributedSchedMemoryUtilsTest WriteToProcFile_001 end" << std::endl;
}

/**
 * @tc.name: WriteToProcFile_002
 * @tc.desc: test WriteToProcFile with non-existent path returns early
 * @tc.type: FUNC
 */
HWTEST_F(DistributedSchedMemoryUtilsTest, WriteToProcFile_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest WriteToProcFile_002 begin" << std::endl;
    DistributedSchedMemoryUtils& instance = DistributedSchedMemoryUtils::GetInstance();
    std::string nonExistentPath = "/proc/0/nonexistent_path_for_test";
    std::string content = "file";
    EXPECT_NO_FATAL_FAILURE(instance.WriteToProcFile(nonExistentPath, content));
    DTEST_LOG << "DistributedSchedMemoryUtilsTest WriteToProcFile_002 end" << std::endl;
}

/**
 * @tc.name: WriteToProcFile_003
 * @tc.desc: test WriteToProcFile with valid reclaim path
 * @tc.type: FUNC
 */
HWTEST_F(DistributedSchedMemoryUtilsTest, WriteToProcFile_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest WriteToProcFile_003 begin" << std::endl;
    DistributedSchedMemoryUtils& instance = DistributedSchedMemoryUtils::GetInstance();
    pid_t pid = getpid();
    std::string path = "/proc/" + std::to_string(pid) + "/reclaim";
    std::string content = "file";
    EXPECT_NO_FATAL_FAILURE(instance.WriteToProcFile(path, content));
    DTEST_LOG << "DistributedSchedMemoryUtilsTest WriteToProcFile_003 end" << std::endl;
}

/**
 * @tc.name: WriteToProcFile_004
 * @tc.desc: test WriteToProcFile with empty content
 * @tc.type: FUNC
 */
HWTEST_F(DistributedSchedMemoryUtilsTest, WriteToProcFile_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest WriteToProcFile_004 begin" << std::endl;
    DistributedSchedMemoryUtils& instance = DistributedSchedMemoryUtils::GetInstance();
    pid_t pid = getpid();
    std::string path = "/proc/" + std::to_string(pid) + "/reclaim";
    std::string content = "";
    EXPECT_NO_FATAL_FAILURE(instance.WriteToProcFile(path, content));
    DTEST_LOG << "DistributedSchedMemoryUtilsTest WriteToProcFile_004 end" << std::endl;
}

/**
 * @tc.name: WriteToProcFile_005
 * @tc.desc: test WriteToProcFile with path exceeding PATH_MAX
 * @tc.type: FUNC
 */
HWTEST_F(DistributedSchedMemoryUtilsTest, WriteToProcFile_005, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest WriteToProcFile_005 begin" << std::endl;
    DistributedSchedMemoryUtils& instance = DistributedSchedMemoryUtils::GetInstance();
    std::string longPath(PATH_MAX + 1, 'a');
    std::string content = "file";
    EXPECT_NO_FATAL_FAILURE(instance.WriteToProcFile(longPath, content));
    DTEST_LOG << "DistributedSchedMemoryUtilsTest WriteToProcFile_005 end" << std::endl;
}

/**
 * @tc.name: ReclaimNow_003
 * @tc.desc: test ReclaimNow after calling WriteToProcFile directly
 * @tc.type: FUNC
 */
HWTEST_F(DistributedSchedMemoryUtilsTest, ReclaimNow_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedMemoryUtilsTest ReclaimNow_003 begin" << std::endl;
    DistributedSchedMemoryUtils& instance = DistributedSchedMemoryUtils::GetInstance();
    std::string emptyPath = "";
    std::string content = "1";
    EXPECT_NO_FATAL_FAILURE(instance.WriteToProcFile(emptyPath, content));
    EXPECT_NO_FATAL_FAILURE(instance.ReclaimNow());
    DTEST_LOG << "DistributedSchedMemoryUtilsTest ReclaimNow_003 end" << std::endl;
}

} // namespace DistributedSchedule
} // namespace OHOS
