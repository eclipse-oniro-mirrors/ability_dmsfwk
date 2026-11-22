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

#include "abilityconnectionmanagerstub_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>

#include "ability_connection_manager_stub.h"
#include "message_parcel.h"

namespace OHOS {
namespace DistributedCollab {
namespace {
constexpr size_t THRESHOLD = 10;
constexpr uint32_t MAX_CALL_TRANSACTION = 10;

class MockAbilityConnectionManagerStub final : public AbilityConnectionManagerStub {
public:
    MockAbilityConnectionManagerStub() = default;
    ~MockAbilityConnectionManagerStub() override = default;

    int32_t NotifyCollabResult(int32_t sessionId, int32_t result, const std::string& peerSocketName,
        const std::string& dmsServerToken, const std::string& reason) override
    {
        return 0;
    }

    int32_t NotifyDisconnect(int32_t sessionId) override
    {
        return 0;
    }

    int32_t NotifyWifiOpen(int32_t sessionId) override
    {
        return 0;
    }

    int32_t NotifyPeerVersion(int32_t sessionId, int32_t version) override
    {
        return 0;
    }
};

void FuzzNotifyCollabResult(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    MessageParcel dataParcel;
    MessageParcel reply;
    MessageOption option;

    dataParcel.WriteInterfaceToken(AbilityConnectionManagerStub::GetDescriptor());

    int32_t sessionId = fdp.ConsumeIntegral<int32_t>();
    int32_t result = fdp.ConsumeIntegral<int32_t>();
    std::string peerServerName = fdp.ConsumeRandomLengthString();
    std::string dmsServerToken = fdp.ConsumeRandomLengthString();
    std::string reason = fdp.ConsumeRandomLengthString();

    dataParcel.WriteInt32(sessionId);
    dataParcel.WriteInt32(result);
    dataParcel.WriteString(peerServerName);
    dataParcel.WriteString(dmsServerToken);
    dataParcel.WriteString(reason);

    uint32_t code = static_cast<uint32_t>(IAbilityConnectionManager::Message::NOTIFY_COLLAB_RESULT);
    dataParcel.RewindRead(0);

    MockAbilityConnectionManagerStub stub;
    stub.OnRemoteRequest(code, dataParcel, reply, option);
}

void FuzzNotifyDisconnect(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    MessageParcel dataParcel;
    MessageParcel reply;
    MessageOption option;

    dataParcel.WriteInterfaceToken(AbilityConnectionManagerStub::GetDescriptor());

    int32_t sessionId = fdp.ConsumeIntegral<int32_t>();
    dataParcel.WriteInt32(sessionId);

    uint32_t code = static_cast<uint32_t>(IAbilityConnectionManager::Message::NOTIFY_DIS_CONNECT);
    dataParcel.RewindRead(0);

    MockAbilityConnectionManagerStub stub;
    stub.OnRemoteRequest(code, dataParcel, reply, option);
}

void FuzzNotifyWifiOpen(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    MessageParcel dataParcel;
    MessageParcel reply;
    MessageOption option;

    dataParcel.WriteInterfaceToken(AbilityConnectionManagerStub::GetDescriptor());

    int32_t sessionId = fdp.ConsumeIntegral<int32_t>();
    dataParcel.WriteInt32(sessionId);

    uint32_t code = static_cast<uint32_t>(IAbilityConnectionManager::Message::NOTIFY_WIFI_OPEN);
    dataParcel.RewindRead(0);

    MockAbilityConnectionManagerStub stub;
    stub.OnRemoteRequest(code, dataParcel, reply, option);
}

void FuzzNotifyPeerVersion(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    MessageParcel dataParcel;
    MessageParcel reply;
    MessageOption option;

    dataParcel.WriteInterfaceToken(AbilityConnectionManagerStub::GetDescriptor());

    int32_t sessionId = fdp.ConsumeIntegral<int32_t>();
    int32_t version = fdp.ConsumeIntegral<int32_t>();
    dataParcel.WriteInt32(sessionId);
    dataParcel.WriteInt32(version);

    uint32_t code = static_cast<uint32_t>(IAbilityConnectionManager::Message::NOTIFY_PEER_VERSION);
    dataParcel.RewindRead(0);

    MockAbilityConnectionManagerStub stub;
    stub.OnRemoteRequest(code, dataParcel, reply, option);
}

void FuzzOnRemoteRequestRandom(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    MessageParcel dataParcel;
    MessageParcel reply;
    MessageOption option;

    dataParcel.WriteInterfaceToken(AbilityConnectionManagerStub::GetDescriptor());

    std::string randomData = fdp.ConsumeRandomLengthString();
    dataParcel.WriteBuffer(randomData.c_str(), randomData.size());

    uint32_t code = fdp.ConsumeIntegralInRange<uint32_t>(0, MAX_CALL_TRANSACTION);
    dataParcel.RewindRead(0);

    MockAbilityConnectionManagerStub stub;
    stub.OnRemoteRequest(code, dataParcel, reply, option);
}
} // namespace
} // namespace DistributedCollab
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < OHOS::DistributedCollab::THRESHOLD) {
        return 0;
    }

    OHOS::DistributedCollab::FuzzNotifyCollabResult(data, size);
    OHOS::DistributedCollab::FuzzNotifyDisconnect(data, size);
    OHOS::DistributedCollab::FuzzNotifyWifiOpen(data, size);
    OHOS::DistributedCollab::FuzzNotifyPeerVersion(data, size);
    OHOS::DistributedCollab::FuzzOnRemoteRequestRandom(data, size);
    return 0;
}