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

#include "device_selection_notifier_proxy_test.h"

#include "continuation_result.h"
#include "iremote_object.h"
#include "message_option.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
const std::string SELECTED_DEVICE_ID1 = "selected deviceId1";
const std::string SELECTED_DEVICE_ID2 = "selected deviceId2";
const std::string SELECTED_DEVICE_TYPE1 = "selected deviceType1";
const std::string SELECTED_DEVICE_TYPE2 = "selected deviceType2";
const std::string SELECTED_DEVICE_NAME1 = "selected deviceName1";
const std::string SELECTED_DEVICE_NAME2 = "selected deviceName2";
} // namespace

class TestableDeviceSelectionNotifierProxy final: public DeviceSelectionNotifierProxy {
public:
    explicit TestableDeviceSelectionNotifierProxy(const sptr<IRemoteObject>& impl)
        : DeviceSelectionNotifierProxy(impl) {}
    sptr<IRemoteObject> GetRemote()
    {
        return Remote();
    }
};

void DeviceSelectionNotifierProxyTest::SetUpTestCase()
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest::SetUpTestCase" << std::endl;
}

void DeviceSelectionNotifierProxyTest::TearDownTestCase()
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest::TearDownTestCase" << std::endl;
}

void DeviceSelectionNotifierProxyTest::SetUp()
{
    impl_ = new MockRemoteStub();
    DTEST_LOG << "DeviceSelectionNotifierProxyTest::SetUp" << std::endl;
    remote_ = new MockRecordingRemote();
    proxy_ = std::make_shared<DeviceSelectionNotifierProxy>(remote_);
}

void DeviceSelectionNotifierProxyTest::TearDown()
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest::TearDown" << std::endl;
    proxy_ = nullptr;
    remote_ = nullptr;
}

/**
 * @tc.name: DeviceSelectionNotifierProxyTest_001
 * @tc.desc: OnDeviceConnect with empty results sends request with EVENT_DEVICE_CONNECT
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierProxyTest, DeviceSelectionNotifierProxyTest_001, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest_001 begin" << std::endl;
    ASSERT_NE(proxy_, nullptr);
    std::vector<ContinuationResult> results;
    EXPECT_NO_FATAL_FAILURE(proxy_->OnDeviceConnect(results));
    EXPECT_TRUE(remote_->called_);
    EXPECT_EQ(remote_->lastCode_, static_cast<uint32_t>(IDRequestInterfaceCode::EVENT_DEVICE_CONNECT));
    DTEST_LOG << "DeviceSelectionNotifierProxyTest_001 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierProxyTest_002
 * @tc.desc: OnDeviceDisconnect sends request with EVENT_DEVICE_DISCONNECT
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierProxyTest, DeviceSelectionNotifierProxyTest_002, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest_002 begin" << std::endl;
    ASSERT_NE(proxy_, nullptr);
    std::vector<ContinuationResult> results;
    EXPECT_NO_FATAL_FAILURE(proxy_->OnDeviceDisconnect(results));
    EXPECT_TRUE(remote_->called_);
    EXPECT_EQ(remote_->lastCode_, static_cast<uint32_t>(IDRequestInterfaceCode::EVENT_DEVICE_DISCONNECT));
    DTEST_LOG << "DeviceSelectionNotifierProxyTest_002 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierProxyTest_003
 * @tc.desc: OnDeviceConnect with non-empty results does not crash
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierProxyTest, DeviceSelectionNotifierProxyTest_003, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest_003 begin" << std::endl;
    ASSERT_NE(proxy_, nullptr);
    std::vector<ContinuationResult> results;
    ContinuationResult r;
    r.SetDeviceId("dev1");
    r.SetDeviceType("tablet");
    r.SetDeviceName("MyTablet");
    results.push_back(r);
    EXPECT_NO_FATAL_FAILURE(proxy_->OnDeviceConnect(results));
    EXPECT_TRUE(remote_->called_);
    DTEST_LOG << "DeviceSelectionNotifierProxyTest_003 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierProxyTest_004
 * @tc.desc: OnDeviceDisconnect with non-empty results does not crash
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierProxyTest, DeviceSelectionNotifierProxyTest_004, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest_004 begin" << std::endl;
    ASSERT_NE(proxy_, nullptr);
    std::vector<ContinuationResult> results;
    ContinuationResult r;
    r.SetDeviceId("dev2");
    results.push_back(r);
    EXPECT_NO_FATAL_FAILURE(proxy_->OnDeviceDisconnect(results));
    EXPECT_TRUE(remote_->called_);
    DTEST_LOG << "DeviceSelectionNotifierProxyTest_004 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierProxyTest_005
 * @tc.desc: test OnDeviceConnect with single continuationResult
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierProxyTest, DeviceSelectionNotifierProxyTest_005, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_005 begin" << std::endl;
    ASSERT_NE(nullptr, impl_);
    DeviceSelectionNotifierProxy proxy(impl_);
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    proxy.OnDeviceConnect(continuationResults);
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_005 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierProxyTest_006
 * @tc.desc: test OnDeviceDisconnect with single continuationResult
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierProxyTest, DeviceSelectionNotifierProxyTest_006, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_006 begin" << std::endl;
    ASSERT_NE(nullptr, impl_);
    DeviceSelectionNotifierProxy proxy(impl_);
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    proxy.OnDeviceDisconnect(continuationResults);
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_006 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierProxyTest_007
 * @tc.desc: test both OnDeviceConnect and OnDeviceDisconnect in sequence
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierProxyTest, DeviceSelectionNotifierProxyTest_007, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_007 begin" << std::endl;
    ASSERT_NE(nullptr, impl_);
    DeviceSelectionNotifierProxy proxy(impl_);
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    proxy.OnDeviceConnect(continuationResults);
    proxy.OnDeviceDisconnect(continuationResults);
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_007 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierProxyTest_008
 * @tc.desc: test Remote() returns the impl object passed to constructor
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierProxyTest, DeviceSelectionNotifierProxyTest_008, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_008 begin" << std::endl;
    ASSERT_NE(nullptr, impl_);
    TestableDeviceSelectionNotifierProxy proxy(impl_);
    sptr<IRemoteObject> remote = proxy.GetRemote();
    EXPECT_EQ(impl_, remote);
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_008 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierProxyTest_009
 * @tc.desc: test multiple proxy instances with different remote objects
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierProxyTest, DeviceSelectionNotifierProxyTest_009, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_009 begin" << std::endl;
    sptr<IRemoteObject> impl1 = new MockRemoteStub();
    sptr<IRemoteObject> impl2 = new MockRemoteStub();
    TestableDeviceSelectionNotifierProxy proxy1(impl1);
    TestableDeviceSelectionNotifierProxy proxy2(impl2);
    EXPECT_EQ(impl1, proxy1.GetRemote());
    EXPECT_EQ(impl2, proxy2.GetRemote());
    std::vector<ContinuationResult> continuationResults;
    proxy1.OnDeviceConnect(continuationResults);
    proxy2.OnDeviceDisconnect(continuationResults);
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_009 end" << std::endl;
}

/**
 * @tc.name: DeviceSelectionNotifierProxyTest_010
 * @tc.desc: test repeated calls to OnDeviceConnect
 * @tc.type: FUNC
 */
HWTEST_F(DeviceSelectionNotifierProxyTest, DeviceSelectionNotifierProxyTest_010, TestSize.Level3)
{
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_010 begin" << std::endl;
    ASSERT_NE(nullptr, impl_);
    DeviceSelectionNotifierProxy proxy(impl_);
    std::vector<ContinuationResult> continuationResults;
    ContinuationResult continuationResult;
    continuationResult.SetDeviceId(SELECTED_DEVICE_ID1);
    continuationResult.SetDeviceType(SELECTED_DEVICE_TYPE1);
    continuationResult.SetDeviceName(SELECTED_DEVICE_NAME1);
    continuationResults.emplace_back(continuationResult);
    proxy.OnDeviceConnect(continuationResults);
    proxy.OnDeviceConnect(continuationResults);
    proxy.OnDeviceConnect(continuationResults);
    DTEST_LOG << "DeviceSelectionNotifierProxyTest DeviceSelectionNotifierProxyTest_010 end" << std::endl;
}
} // namespace DistributedSchedule
} // namespace OHOS
