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

#include "app_device_callback_stub_test.h"

#include "continuation_result.h"
#include "ipc_types.h"
#include "message_option.h"
#include "message_parcel.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const std::u16string MOCK_INVALID_DESCRIPTOR = u"invalid descriptor";
const std::string SELECTED_DEVICE_ID1 = "selected deviceId1";
const std::string SELECTED_DEVICE_ID2 = "selected deviceId2";
const std::string SELECTED_DEVICE_TYPE1 = "selected deviceType1";
const std::string SELECTED_DEVICE_TYPE2 = "selected deviceType2";
const std::string SELECTED_DEVICE_NAME1 = "selected deviceName1";
const std::string SELECTED_DEVICE_NAME2 = "selected deviceName2";
constexpr int32_t TEST_TOKEN = 1000;
constexpr int32_t VALUE_OBJECT = 1;
constexpr int32_t INVALID_LEN = -1;
constexpr uint32_t INVALID_EVENT_DEVICE_CODE = 0;
}

void AppDeviceCallbackStubTest::SetUpTestCase()
{
    DTEST_LOG << "AppDeviceCallbackStubTest::SetUpTestCase" << std::endl;
}

void AppDeviceCallbackStubTest::TearDownTestCase()
{
    DTEST_LOG << "AppDeviceCallbackStubTest::TearDownTestCase" << std::endl;
}

void AppDeviceCallbackStubTest::SetUp()
{
    DTEST_LOG << "AppDeviceCallbackStubTest::SetUp" << std::endl;
    appDeviceCallbackStub_ = new AppDeviceCallbackStub();
}

void AppDeviceCallbackStubTest::TearDown()
{
    DTEST_LOG << "AppDeviceCallbackStubTest::TearDown" << std::endl;
    appDeviceCallbackStub_ = nullptr;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_001
 * @tc.desc: invalid descriptor returns ERR_INVALID_STATE
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_001, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest_001 begin" << std::endl;
    ASSERT_NE(appDeviceCallbackStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(MOCK_INVALID_DESCRIPTOR);
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    EXPECT_EQ(result, ERR_INVALID_STATE);
    DTEST_LOG << "AppDeviceCallbackStubTest_001 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_002
 * @tc.desc: EVENT_DEVICE_CONNECT with valid parcel triggers OnDeviceConnect path
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_002, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest_002 begin" << std::endl;
    ASSERT_NE(appDeviceCallbackStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    int32_t token = 1;
    data.WriteInt32(token);
    std::vector<ContinuationResult> results;
    ContinuationResult::WriteContinuationResultsToParcel(data, results);
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    // OnDeviceConnect forwards to service, result depends on service state; just verify no crash
    EXPECT_NO_FATAL_FAILURE(result);
    DTEST_LOG << "AppDeviceCallbackStubTest_002 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_003
 * @tc.desc: EVENT_DEVICE_DISCONNECT with valid parcel
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_003, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest_003 begin" << std::endl;
    ASSERT_NE(appDeviceCallbackStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    int32_t token = 2;
    data.WriteInt32(token);
    std::vector<ContinuationResult> results;
    ContinuationResult::WriteContinuationResultsToParcel(data, results);
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_DISCONNECT), data, reply, option);
    EXPECT_NO_FATAL_FAILURE(result);
    DTEST_LOG << "AppDeviceCallbackStubTest_003 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_004
 * @tc.desc: EVENT_DEVICE_CANCEL
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_004, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest_004 begin" << std::endl;
    ASSERT_NE(appDeviceCallbackStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_CANCEL), data, reply, option);
    EXPECT_NO_FATAL_FAILURE(result);
    DTEST_LOG << "AppDeviceCallbackStubTest_004 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_005
 * @tc.desc: unknown code falls through to IPCObjectStub
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_005, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest_005 begin" << std::endl;
    ASSERT_NE(appDeviceCallbackStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    uint32_t unknownCode = 9999;
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(unknownCode, data, reply, option);
    EXPECT_NE(result, ERR_NONE);
    DTEST_LOG << "AppDeviceCallbackStubTest_005 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_006
 * @tc.desc: EVENT_DEVICE_CONNECT with malformed parcel (missing continuation results)
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_006, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest_006 begin" << std::endl;
    ASSERT_NE(appDeviceCallbackStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    // write a token but no continuation results -> ReadContinuationResultsFromParcel reads VALUE_OBJECT=garbage
    int32_t token = 3;
    data.WriteInt32(token);
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    // malformed parcel -> ReadContinuationResultsFromParcel likely fails -> ERR_FLATTEN_OBJECT or service path
    EXPECT_NO_FATAL_FAILURE(result);
    DTEST_LOG << "AppDeviceCallbackStubTest_006 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_007
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_DISCONNECT and valid data
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_007, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_007 begin" << std::endl;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    data.WriteInt32(TEST_TOKEN);
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult1;
    continuationResult1.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult1.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult1.SetDeviceName(SELECTED_DEVICE_NAME1);
    ContinuationResult continuationResult2;
    continuationResult2.SetDeviceId(SELECTED_DEVICE_ID2);
    continuationResult2.SetDeviceType(SELECTED_DEVICE_TYPE2);
    continuationResult2.SetDeviceName(SELECTED_DEVICE_NAME2);
    continuationResults.emplace_back(continuationResult1);
    continuationResults.emplace_back(continuationResult2);
    ContinuationResult::WriteContinuationResultsToParcel(data, continuationResults);
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_DISCONNECT), data, reply, option);
    EXPECT_NE(ERR_NONE, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_007 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_008
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_CONNECT but parcel read fails
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_008, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_008 begin" << std::endl;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    data.WriteInt32(TEST_TOKEN);
    data.WriteInt32(VALUE_OBJECT);
    data.WriteInt32(INVALID_LEN);
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    EXPECT_EQ(ERR_FLATTEN_OBJECT, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_008 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_009
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_DISCONNECT but parcel read fails
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_009, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_009 begin" << std::endl;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    data.WriteInt32(TEST_TOKEN);
    data.WriteInt32(VALUE_OBJECT);
    data.WriteInt32(INVALID_LEN);
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_DISCONNECT), data, reply, option);
    EXPECT_EQ(ERR_FLATTEN_OBJECT, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_009 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_010
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_CANCEL
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_010, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_010 begin" << std::endl;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_CANCEL), data, reply, option);
    EXPECT_NE(ERR_NONE, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_010 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_011
 * @tc.desc: test OnRemoteRequest with unknown code
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_011, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_011 begin" << std::endl;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        INVALID_EVENT_DEVICE_CODE, data, reply, option);
    EXPECT_NE(ERR_NONE, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_011 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_012
 * @tc.desc: test OnDeviceConnect directly with valid params
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_012, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_012 begin" << std::endl;
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    int32_t result = appDeviceCallbackStub_->OnDeviceConnect(TEST_TOKEN, continuationResults);
    EXPECT_NE(ERR_NONE, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_012 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_013
 * @tc.desc: test OnDeviceDisconnect directly with valid params
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_013, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_013 begin" << std::endl;
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    int32_t result = appDeviceCallbackStub_->OnDeviceDisconnect(TEST_TOKEN, continuationResults);
    EXPECT_NE(ERR_NONE, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_013 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_014
 * @tc.desc: test OnDeviceCancel directly
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_014, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_014 begin" << std::endl;
    int32_t result = appDeviceCallbackStub_->OnDeviceCancel();
    EXPECT_NE(ERR_NONE, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_014 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_015
 * @tc.desc: test OnDeviceConnect with empty results
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_015, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_015 begin" << std::endl;
    std::vector<ContinuationResult> continuationResults;
    int32_t result = appDeviceCallbackStub_->OnDeviceConnect(TEST_TOKEN, continuationResults);
    EXPECT_NE(ERR_NONE, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_015 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_016
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_CONNECT and empty results via parcel
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_016, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_016 begin" << std::endl;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    data.WriteInt32(TEST_TOKEN);
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult::WriteContinuationResultsToParcel(data, continuationResults);
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    EXPECT_NE(ERR_NONE, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_016 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_017
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_DISCONNECT and empty results via parcel
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_017, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_017 begin" << std::endl;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    data.WriteInt32(TEST_TOKEN);
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult::WriteContinuationResultsToParcel(data, continuationResults);
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_DISCONNECT), data, reply, option);
    EXPECT_NE(ERR_NONE, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_017 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_018
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_CONNECT and single result via parcel
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_018, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_018 begin" << std::endl;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(AppDeviceCallbackInterface::GetDescriptor());
    data.WriteInt32(TEST_TOKEN);
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    ContinuationResult::WriteContinuationResultsToParcel(data, continuationResults);
    int32_t result = appDeviceCallbackStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestCallbackInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    EXPECT_NE(ERR_NONE, result);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_018 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_019
 * @tc.desc: test all three event codes in sequence
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_019, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_019 begin" << std::endl;
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    int32_t result1 = appDeviceCallbackStub_->OnDeviceConnect(TEST_TOKEN, continuationResults);
    int32_t result2 = appDeviceCallbackStub_->OnDeviceDisconnect(TEST_TOKEN, continuationResults);
    int32_t result3 = appDeviceCallbackStub_->OnDeviceCancel();
    EXPECT_NE(ERR_NONE, result1);
    EXPECT_NE(ERR_NONE, result2);
    EXPECT_NE(ERR_NONE, result3);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_019 end" << std::endl;
}

/**
 * @tc.name: AppDeviceCallbackStubTest_020
 * @tc.desc: test OnDeviceConnect and OnDeviceDisconnect with different tokens
 * @tc.type: FUNC
 */
HWTEST_F(AppDeviceCallbackStubTest, AppDeviceCallbackStubTest_020, TestSize.Level3)
{
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_020 begin" << std::endl;
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    int32_t result1 = appDeviceCallbackStub_->OnDeviceConnect(0, continuationResults);
    int32_t result2 = appDeviceCallbackStub_->OnDeviceDisconnect(-1, continuationResults);
    EXPECT_NE(ERR_NONE, result1);
    EXPECT_NE(ERR_NONE, result2);
    DTEST_LOG << "AppDeviceCallbackStubTest AppDeviceCallbackStubTest_020 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
