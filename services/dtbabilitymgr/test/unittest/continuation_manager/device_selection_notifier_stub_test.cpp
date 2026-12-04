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

#include "device_selection_notifier_stub_test.h"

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
constexpr int32_t VALUE_NULL = -1;
constexpr int32_t VALUE_OBJECT = 1;
constexpr int32_t INVALID_LEN = -1;
constexpr uint32_t INVALID_EVENT_DEVICE_CODE = 0;
}

void DeviceSelectionNotifierStubTestImpl::OnDeviceConnect(
    const std::vector<ContinuationResult>& continuationResults)
{
    connectCount++;
    lastConnectResults = continuationResults;
}

void DeviceSelectionNotifierStubTestImpl::OnDeviceDisconnect(
    const std::vector<ContinuationResult>& continuationResults)
{
    disconnectCount++;
    lastDisconnectResults = continuationResults;
}

void DeviceSelectionNotifierStubTest::SetUpTestCase()
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest::SetUpTestCase" << std::endl;
}

void DeviceSelectionNotifierStubTest::TearDownTestCase()
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest::TearDownTestCase" << std::endl;
}

void DeviceSelectionNotifierStubTest::SetUp()
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest::SetUp" << std::endl;
    notifierStub_ = new MockDeviceSelectionNotifier();
}

void DeviceSelectionNotifierStubTest::TearDown()
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest::TearDown" << std::endl;
    notifierStub_ = nullptr;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_001
 * @tc.desc: invalid descriptor returns ERR_INVALID_VALUE
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_001, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest_001 begin" << std::endl;
    ASSERT_NE(notifierStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(MOCK_INVALID_DESCRIPTOR);
    int32_t result = notifierStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    EXPECT_EQ(result, ERR_INVALID_VALUE);
    DTEST_LOG << "DeviceSelectionNotifierStubTest_001 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_002
 * @tc.desc: EVENT_DEVICE_CONNECT with valid parcel dispatches OnDeviceConnect
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_002, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest_002 begin" << std::endl;
    ASSERT_NE(notifierStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
    std::vector<ContinuationResult> results;
    ContinuationResult r;
    r.SetDeviceId("dev1");
    results.push_back(r);
    ContinuationResult::WriteContinuationResultsToParcel(data, results);
    int32_t result = notifierStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    EXPECT_EQ(result, ERR_OK);
    EXPECT_TRUE(notifierStub_->connectCalled_);
    EXPECT_EQ(notifierStub_->lastResults_.size(), results.size());
    DTEST_LOG << "DeviceSelectionNotifierStubTest_002 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_003
 * @tc.desc: EVENT_DEVICE_DISCONNECT with valid parcel dispatches OnDeviceDisconnect
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_003, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest_003 begin" << std::endl;
    ASSERT_NE(notifierStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
    std::vector<ContinuationResult> results;
    ContinuationResult::WriteContinuationResultsToParcel(data, results);
    int32_t result = notifierStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestInterfaceCode::EVENT_DEVICE_DISCONNECT), data, reply, option);
    EXPECT_EQ(result, ERR_OK);
    EXPECT_TRUE(notifierStub_->disconnectCalled_);
    DTEST_LOG << "DeviceSelectionNotifierStubTest_003 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_004
 * @tc.desc: unknown code falls through to IPCObjectStub
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_004, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest_004 begin" << std::endl;
    ASSERT_NE(notifierStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
    uint32_t unknownCode = 9999;
    int32_t result = notifierStub_->OnRemoteRequest(unknownCode, data, reply, option);
    EXPECT_NE(result, ERR_OK);
    DTEST_LOG << "DeviceSelectionNotifierStubTest_004 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_005
 * @tc.desc: EVENT_DEVICE_CONNECT with empty results
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_005, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest_005 begin" << std::endl;
    ASSERT_NE(notifierStub_, nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
    std::vector<ContinuationResult> emptyResults;
    ContinuationResult::WriteContinuationResultsToParcel(data, emptyResults);
    int32_t result = notifierStub_->OnRemoteRequest(
        static_cast<uint32_t>(IDRequestInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    EXPECT_EQ(result, ERR_OK);
    EXPECT_TRUE(notifierStub_->connectCalled_);
    EXPECT_TRUE(notifierStub_->lastResults_.empty());
    DTEST_LOG << "DeviceSelectionNotifierStubTest_005 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_006
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_CONNECT but parcel read fails
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_006, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_006 begin" << std::endl;
    DeviceSelectionNotifierStubTestImpl stub;
    MessageParcel data;
    data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
    data.WriteInt32(VALUE_OBJECT);
    data.WriteInt32(INVALID_LEN);
    MessageParcel reply;
    MessageOption option;
    int32_t result = stub.OnRemoteRequest(static_cast<uint32_t>
        (IDRequestInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    EXPECT_EQ(ERR_FLATTEN_OBJECT, result);
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_006 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_007
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_DISCONNECT but parcel read fails
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_007, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_007 begin" << std::endl;
    DeviceSelectionNotifierStubTestImpl stub;
    MessageParcel data;
    data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
    data.WriteInt32(VALUE_OBJECT);
    data.WriteInt32(INVALID_LEN);
    MessageParcel reply;
    MessageOption option;
    int32_t result = stub.OnRemoteRequest(static_cast<uint32_t>
        (IDRequestInterfaceCode::EVENT_DEVICE_DISCONNECT), data, reply, option);
    EXPECT_EQ(ERR_FLATTEN_OBJECT, result);
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_007 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_008
 * @tc.desc: test OnRemoteRequest with unknown code
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_008, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_008 begin" << std::endl;
    DeviceSelectionNotifierStubTestImpl stub;
    MessageParcel data;
    data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
    MessageParcel reply;
    MessageOption option;
    int32_t result = stub.OnRemoteRequest(INVALID_EVENT_DEVICE_CODE, data, reply, option);
    EXPECT_NE(ERR_OK, result);
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_008 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_009
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_CONNECT and empty continuationResults
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_009, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_009 begin" << std::endl;
    DeviceSelectionNotifierStubTestImpl stub;
    MessageParcel data;
    data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
    std::vector<ContinuationResult> continuationResults;
    bool writeResult = ContinuationResult::WriteContinuationResultsToParcel(data, continuationResults);
    ASSERT_NE(false, writeResult);
    MessageParcel reply;
    MessageOption option;
    int32_t result = stub.OnRemoteRequest(static_cast<uint32_t>
        (IDRequestInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    EXPECT_EQ(ERR_OK, result);
    EXPECT_EQ(1, stub.connectCount);
    EXPECT_EQ(0u, stub.lastConnectResults.size());
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_009 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_010
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_DISCONNECT and empty continuationResults
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_010, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_010 begin" << std::endl;
    DeviceSelectionNotifierStubTestImpl stub;
    MessageParcel data;
    data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
    std::vector<ContinuationResult> continuationResults;
    bool writeResult = ContinuationResult::WriteContinuationResultsToParcel(data, continuationResults);
    ASSERT_NE(false, writeResult);
    MessageParcel reply;
    MessageOption option;
    int32_t result = stub.OnRemoteRequest(static_cast<uint32_t>
        (IDRequestInterfaceCode::EVENT_DEVICE_DISCONNECT), data, reply, option);
    EXPECT_EQ(ERR_OK, result);
    EXPECT_EQ(1, stub.disconnectCount);
    EXPECT_EQ(0u, stub.lastDisconnectResults.size());
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_010 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_011
 * @tc.desc: test OnRemoteRequest with EVENT_DEVICE_CONNECT and single result
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_011, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_011 begin" << std::endl;
    DeviceSelectionNotifierStubTestImpl stub;
    MessageParcel data;
    data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    bool writeResult = ContinuationResult::WriteContinuationResultsToParcel(data, continuationResults);
    ASSERT_NE(false, writeResult);
    MessageParcel reply;
    MessageOption option;
    int32_t result = stub.OnRemoteRequest(static_cast<uint32_t>
        (IDRequestInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    EXPECT_EQ(ERR_OK, result);
    EXPECT_EQ(1, stub.connectCount);
    EXPECT_EQ(1u, stub.lastConnectResults.size());
    EXPECT_EQ(SELECTED_DEVICE_ID1, stub.lastConnectResults[0].GetDeviceId());
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_011 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierStubTest_012
 * @tc.desc: test multiple OnRemoteRequest calls increment counters correctly
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierStubTest, DeviceSelectionNotifierStubTest_012, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_012 begin" << std::endl;
    DeviceSelectionNotifierStubTestImpl stub;
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    MessageParcel reply;
    MessageOption option;
    for (int32_t i = 0; i < 3; ++i) {
        MessageParcel data;
        data.WriteInterfaceToken(IDeviceSelectionNotifier::GetDescriptor());
        ContinuationResult::WriteContinuationResultsToParcel(data, continuationResults);
        stub.OnRemoteRequest(static_cast<uint32_t>
            (IDRequestInterfaceCode::EVENT_DEVICE_CONNECT), data, reply, option);
    }
    EXPECT_EQ(3, stub.connectCount);
    EXPECT_EQ(0, stub.disconnectCount);
    DTEST_LOG << "DeviceSelectionNotifierStubTest DeviceSelectionNotifierStubTest_012 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
