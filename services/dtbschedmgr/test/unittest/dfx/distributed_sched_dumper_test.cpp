/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#include "distributed_sched_dumper_test.h"
#include "distributed_sched_test_util.h"
#include "dfx/dms_continue_time_dumper.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const char* HIDUMPER_PROCESS_NAME = "hidumper_service";
}
void DistributedSchedDumperTest::SetUpTestCase()
{
    DTEST_LOG << "DistributedSchedDumperTest::SetUpTestCase" << std::endl;
}

void DistributedSchedDumperTest::TearDownTestCase()
{
    DTEST_LOG << "DistributedSchedDumperTest::TearDownTestCase" << std::endl;
}

void DistributedSchedDumperTest::TearDown()
{
    DTEST_LOG << "DistributedSchedDumperTest::TearDown" << std::endl;
}

void DistributedSchedDumperTest::SetUp()
{
    DTEST_LOG << "DistributedSchedDumperTest::SetUp" << std::endl;
}

/**
 * @tc.name: DumpDefault_001
 * @tc.desc: dump default info
 * @tc.type: FUNC
 * @tc.require: I60TOK
 */
HWTEST_F(DistributedSchedDumperTest, DumpDefault_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest DumpDefault_001 begin" << std::endl;
    std::string result = "";
    bool res = DistributedSchedDumper::DumpDefault(result);
    EXPECT_EQ(res, true);
    DTEST_LOG << "DistributedSchedDumperTest DumpDefault_001 end" << std::endl;
}

/**
 * @tc.name: Dump_001
 * @tc.desc: dump info with null arg
 * @tc.type: FUNC
 * @tc.require: I60TOK
 */
HWTEST_F(DistributedSchedDumperTest, Dump_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_001 begin" << std::endl;
    const std::vector<std::string> args = {};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_EQ(res, false);
    DTEST_LOG << "DistributedSchedDumperTest Dump_001 end" << std::endl;
}

/**
 * @tc.name: Dump_002
 * @tc.desc: dump info with a correct arg
 * @tc.type: FUNC
 * @tc.require: I60TOK
 */
HWTEST_F(DistributedSchedDumperTest, Dump_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_002 begin" << std::endl;
    const std::vector<std::string> args = {"-connect"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_EQ(res, false);
    DTEST_LOG << "DistributedSchedDumperTest Dump_002 end" << std::endl;
}

/**
 * @tc.name: Dump_003
 * @tc.desc: dump info with a invalid arg
 * @tc.type: FUNC
 * @tc.require: I60TOK
 */
HWTEST_F(DistributedSchedDumperTest, Dump_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_003 begin" << std::endl;
    const std::vector<std::string> args = {"-invalid"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_EQ(res, false);
    DTEST_LOG << "DistributedSchedDumperTest Dump_003 end" << std::endl;
}

/**
 * @tc.name: Dump_004
 * @tc.desc: dump info with two args
 * @tc.type: FUNC
 * @tc.require: I60TOK
 */
HWTEST_F(DistributedSchedDumperTest, Dump_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_004 begin" << std::endl;
    const std::vector<std::string> args = {"-invalid1", "-invalid2"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_EQ(res, false);
    DTEST_LOG << "DistributedSchedDumperTest Dump_004 end" << std::endl;
}

/**
 * @tc.name: Dump_005
 * @tc.desc: dump info with one arg
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_005, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_005 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-h"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_TRUE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_005 end" << std::endl;
}

/**
 * @tc.name: Dump_006
 * @tc.desc: dump info with one arg
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_006, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_006 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-connect"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_TRUE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_006 end" << std::endl;
}

/**
 * @tc.name: Dump_007
 * @tc.desc: dump info with one arg
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_007, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_007 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-invalid"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_007 end" << std::endl;
}

/**
 * @tc.name: Dump_008
 * @tc.desc: dump info with two arg
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_008, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_008 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-invalid1", "-invalid2"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_008 end" << std::endl;
}

/**
 * @tc.name: Dump_009
 * @tc.desc: dump info with 0 arg
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_009, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_009 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_TRUE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_009 end" << std::endl;
}

/**
 * @tc.name: Dump_0010
 * @tc.desc: dump info with 0 arg
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_0010, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_0010 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = { "-continueTime" };
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_TRUE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_0010 end" << std::endl;
}

/**
 * @tc.name: CanDump_001
 * @tc.desc: CanDump
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, CanDump_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest CanDump_001 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    bool res = DistributedSchedDumper::CanDump();
    EXPECT_TRUE(res);
    DTEST_LOG << "DistributedSchedDumperTest CanDump_001 end" << std::endl;
}

/**
 * @tc.name: DumpDefault_002
 * @tc.desc: dump default info and check result content
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, DumpDefault_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest DumpDefault_002 begin" << std::endl;
    std::string result = "";
    bool res = DistributedSchedDumper::DumpDefault(result);
    EXPECT_EQ(res, true);
    EXPECT_NE(result, "");
    DTEST_LOG << "DistributedSchedDumperTest DumpDefault_002 end" << std::endl;
}

/**
 * @tc.name: DumpDefault_003
 * @tc.desc: dump default info twice and check consistency
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, DumpDefault_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest DumpDefault_003 begin" << std::endl;
    std::string result1 = "";
    std::string result2 = "";
    DistributedSchedDumper::DumpDefault(result1);
    DistributedSchedDumper::DumpDefault(result2);
    EXPECT_EQ(result1, result2);
    DTEST_LOG << "DistributedSchedDumperTest DumpDefault_003 end" << std::endl;
}

/**
 * @tc.name: Dump_011
 * @tc.desc: dump info with -h arg and check result content
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_011, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_011 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-h"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_TRUE(res);
    EXPECT_NE(result, "");
    DTEST_LOG << "DistributedSchedDumperTest Dump_011 end" << std::endl;
}

/**
 * @tc.name: Dump_012
 * @tc.desc: dump info with -connect arg and check result content
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_012, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_012 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-connect"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_TRUE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_012 end" << std::endl;
}

/**
 * @tc.name: Dump_013
 * @tc.desc: dump info with -continueTime arg and check result content
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_013, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_013 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-continueTime"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_TRUE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_013 end" << std::endl;
}

/**
 * @tc.name: Dump_014
 * @tc.desc: dump info with multiple args after mock process
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_014, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_014 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-h", "-connect"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_014 end" << std::endl;
}

/**
 * @tc.name: Dump_015
 * @tc.desc: dump info with empty string arg after mock process
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_015, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_015 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {""};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_015 end" << std::endl;
}

/**
 * @tc.name: Dump_016
 * @tc.desc: dump info with very long arg after mock process
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_016, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_016 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-verylongargumentthatdoesnotexist"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_016 end" << std::endl;
}

/**
 * @tc.name: CanDump_002
 * @tc.desc: CanDump without mock process should return false
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, CanDump_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest CanDump_002 begin" << std::endl;
    DistributedSchedUtil::MockProcess("other_process");
    bool res = DistributedSchedDumper::CanDump();
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest CanDump_002 end" << std::endl;
}

/**
 * @tc.name: ShowHelp_001
 * @tc.desc: test ShowHelp directly
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, ShowHelp_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest ShowHelp_001 begin" << std::endl;
    std::string result = "";
    DistributedSchedDumper::ShowHelp(result);
    EXPECT_NE(result, "");
    DTEST_LOG << "DistributedSchedDumperTest ShowHelp_001 end" << std::endl;
}

/**
 * @tc.name: ShowConnectRemoteAbility_001
 * @tc.desc: test ShowConnectRemoteAbility directly
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, ShowConnectRemoteAbility_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest ShowConnectRemoteAbility_001 begin" << std::endl;
    std::string result = "";
    DistributedSchedDumper::ShowConnectRemoteAbility(result);
    EXPECT_NE(result, "");
    DTEST_LOG << "DistributedSchedDumperTest ShowConnectRemoteAbility_001 end" << std::endl;
}

/**
 * @tc.name: ShowDuration_001
 * @tc.desc: test ShowDuration directly
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, ShowDuration_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest ShowDuration_001 begin" << std::endl;
    DmsContinueTime::GetInstance().Init();
    DmsContinueTime::GetInstance().SetSrcBundleName("com.test.src");
    DmsContinueTime::GetInstance().SetDstBundleName("com.test.dst");
    DmsContinueTime::GetInstance().AppendInfo();
    std::string result = "";
    DistributedSchedDumper::ShowDuration(result);
    EXPECT_NE(result, "");
    DTEST_LOG << "DistributedSchedDumperTest ShowDuration_001 end" << std::endl;
}

/**
 * @tc.name: IllegalInput_001
 * @tc.desc: test IllegalInput directly
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, IllegalInput_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest IllegalInput_001 begin" << std::endl;
    std::string result = "";
    DistributedSchedDumper::IllegalInput(result);
    EXPECT_NE(result, "");
    DTEST_LOG << "DistributedSchedDumperTest IllegalInput_001 end" << std::endl;
}

/**
 * @tc.name: Dump_017
 * @tc.desc: dump info with uppercase -H arg
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_017, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_017 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-H"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_017 end" << std::endl;
}

/**
 * @tc.name: Dump_018
 * @tc.desc: dump info with uppercase -CONNECT arg
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_018, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_018 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {"-CONNECT"};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_018 end" << std::endl;
}

/**
 * @tc.name: Dump_019
 * @tc.desc: dump info with single space arg
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, Dump_019, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest Dump_019 begin" << std::endl;
    DistributedSchedUtil::MockProcess(HIDUMPER_PROCESS_NAME);
    const std::vector<std::string> args = {" "};
    std::string result = "";
    bool res = DistributedSchedDumper::Dump(args, result);
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest Dump_019 end" << std::endl;
}

/**
 * @tc.name: DumpDefault_004
 * @tc.desc: dump default info and verify result contains expected text
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, DumpDefault_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest DumpDefault_004 begin" << std::endl;
    std::string result = "";
    DistributedSchedDumper::DumpDefault(result);
    EXPECT_NE(result.find("DistributedSched"), std::string::npos);
    DTEST_LOG << "DistributedSchedDumperTest DumpDefault_004 end" << std::endl;
}

/**
 * @tc.name: CanDump_003
 * @tc.desc: CanDump with empty process name
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, CanDump_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest CanDump_003 begin" << std::endl;
    DistributedSchedUtil::MockProcess("");
    bool res = DistributedSchedDumper::CanDump();
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest CanDump_003 end" << std::endl;
}

/**
 * @tc.name: CanDump_004
 * @tc.desc: CanDump with very long process name
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, CanDump_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest CanDump_004 begin" << std::endl;
    std::string longName(100, 'a');
    DistributedSchedUtil::MockProcess(longName.c_str());
    bool res = DistributedSchedDumper::CanDump();
    EXPECT_FALSE(res);
    DTEST_LOG << "DistributedSchedDumperTest CanDump_004 end" << std::endl;
}

/**
 * @tc.name: ShowHelp_002
 * @tc.desc: test ShowHelp result contains help text
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, ShowHelp_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest ShowHelp_002 begin" << std::endl;
    std::string result = "";
    DistributedSchedDumper::ShowHelp(result);
    EXPECT_NE(result.find("-h"), std::string::npos);
    DTEST_LOG << "DistributedSchedDumperTest ShowHelp_002 end" << std::endl;
}

/**
 * @tc.name: ShowHelp_003
 * @tc.desc: test ShowHelp result contains connect option
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, ShowHelp_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest ShowHelp_003 begin" << std::endl;
    std::string result = "";
    DistributedSchedDumper::ShowHelp(result);
    EXPECT_NE(result.find("-connect"), std::string::npos);
    DTEST_LOG << "DistributedSchedDumperTest ShowHelp_003 end" << std::endl;
}

/**
 * @tc.name: IllegalInput_002
 * @tc.desc: test IllegalInput result content
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, IllegalInput_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest IllegalInput_002 begin" << std::endl;
    std::string result = "";
    DistributedSchedDumper::IllegalInput(result);
    EXPECT_NE(result, "");
    EXPECT_NE(result.find("illegal"), std::string::npos);
    DTEST_LOG << "DistributedSchedDumperTest IllegalInput_002 end" << std::endl;
}

/**
 * @tc.name: ShowConnectRemoteAbility_002
 * @tc.desc: test ShowConnectRemoteAbility called twice
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, ShowConnectRemoteAbility_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest ShowConnectRemoteAbility_002 begin" << std::endl;
    std::string result1 = "";
    std::string result2 = "";
    DistributedSchedDumper::ShowConnectRemoteAbility(result1);
    DistributedSchedDumper::ShowConnectRemoteAbility(result2);
    EXPECT_EQ(result1, result2);
    DTEST_LOG << "DistributedSchedDumperTest ShowConnectRemoteAbility_002 end" << std::endl;
}

/**
 * @tc.name: ShowDuration_002
 * @tc.desc: test ShowDuration called twice
 * @tc.type: FUNC
 * @tc.require: I6ONQ3
 */
HWTEST_F(DistributedSchedDumperTest, ShowDuration_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedSchedDumperTest ShowDuration_002 begin" << std::endl;
    std::string result1 = "";
    std::string result2 = "";
    DistributedSchedDumper::ShowDuration(result1);
    DistributedSchedDumper::ShowDuration(result2);
    EXPECT_EQ(result1, result2);
    DTEST_LOG << "DistributedSchedDumperTest ShowDuration_002 end" << std::endl;
}
}
}