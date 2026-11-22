/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "distributedextensionstub_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>

#include "distributed_extension_stub.h"
#include "message_parcel.h"
#include "want.h"
#include "want_params.h"

namespace OHOS {
namespace DistributedSchedule {
namespace {
constexpr size_t THRESHOLD = 10;
constexpr uint32_t MAX_CALL_TRANSACTION = 10;
constexpr size_t MAX_STRING_LEN = 256;
constexpr size_t RANDOM_BUFFER_LEN = 128;

class MockDExtensionStub final : public DExtensionStub {
public:
    MockDExtensionStub() = default;
    ~MockDExtensionStub() override = default;

    int32_t TriggerOnCreate(AAFwk::Want &want) override
    {
        return 0;
    }

    int32_t TriggerOnDestroy() override
    {
        return 0;
    }

    int32_t TriggerOnCollaborate(AAFwk::WantParams &wantParam) override
    {
        return 0;
    }
};

void FuzzTriggerOnCreate(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    MessageParcel dataParcel;
    MessageParcel reply;
    MessageOption option;

    dataParcel.WriteInterfaceToken(DExtensionStub::GetDescriptor());

    AAFwk::Want want;
    want.SetAction(fdp.ConsumeRandomLengthString(MAX_STRING_LEN));
    dataParcel.WriteParcelable(&want);
    dataParcel.RewindRead(0);

    uint32_t code = static_cast<uint32_t>(IDExtensionInterfaceCode::CMD_ON_CREATE);

    MockDExtensionStub stub;
    stub.OnRemoteRequest(code, dataParcel, reply, option);
}

void FuzzTriggerOnDestroy(const uint8_t* data, size_t size)
{
    (void)data;
    (void)size;

    MessageParcel dataParcel;
    MessageParcel reply;
    MessageOption option;

    dataParcel.WriteInterfaceToken(DExtensionStub::GetDescriptor());
    dataParcel.RewindRead(0);

    uint32_t code = static_cast<uint32_t>(IDExtensionInterfaceCode::CMD_ON_DESTORY);

    MockDExtensionStub stub;
    stub.OnRemoteRequest(code, dataParcel, reply, option);
}

void FuzzTriggerOnCollaborate(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    MessageParcel dataParcel;
    MessageParcel reply;
    MessageOption option;

    dataParcel.WriteInterfaceToken(DExtensionStub::GetDescriptor());

    AAFwk::WantParams wantParams;
    dataParcel.WriteParcelable(&wantParams);
    dataParcel.RewindRead(0);

    uint32_t code = static_cast<uint32_t>(IDExtensionInterfaceCode::CMD_ON_COLLAB_REQUEST);

    MockDExtensionStub stub;
    stub.OnRemoteRequest(code, dataParcel, reply, option);
}

void FuzzOnRemoteRequestRandom(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    MessageParcel dataParcel;
    MessageParcel reply;
    MessageOption option;

    dataParcel.WriteInterfaceToken(DExtensionStub::GetDescriptor());

    std::string randomData = fdp.ConsumeRandomLengthString(RANDOM_BUFFER_LEN);
    dataParcel.WriteBuffer(randomData.c_str(), randomData.size());
    dataParcel.RewindRead(0);

    uint32_t code = fdp.ConsumeIntegralInRange<uint32_t>(0, MAX_CALL_TRANSACTION);

    MockDExtensionStub stub;
    stub.OnRemoteRequest(code, dataParcel, reply, option);
}
} // namespace
} // namespace DistributedSchedule
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < OHOS::DistributedSchedule::THRESHOLD) {
        return 0;
    }

    OHOS::DistributedSchedule::FuzzTriggerOnCreate(data, size);
    OHOS::DistributedSchedule::FuzzTriggerOnDestroy(data, size);
    OHOS::DistributedSchedule::FuzzTriggerOnCollaborate(data, size);
    OHOS::DistributedSchedule::FuzzOnRemoteRequestRandom(data, size);
    return 0;
}