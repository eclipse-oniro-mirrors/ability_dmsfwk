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

#include "channelmanager_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>

#include "channel_manager.h"
#include "av_trans_data_buffer.h"
#include "channel_common_definition.h"

namespace OHOS {
namespace DistributedCollab {
namespace {
    constexpr size_t THRESHOLD = 10;
}

void FuzzInit(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);
    std::string ownerName = fdp.ConsumeRandomLengthString(64);
    ChannelManager::GetInstance().Init(ownerName);
}

void FuzzCreateServerChannel(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    std::string channelName = fdp.ConsumeRandomLengthString(32);
    int32_t dataTypeVal = fdp.ConsumeIntegralInRange<int32_t>(0, 3);
    ChannelDataType dataType = static_cast<ChannelDataType>(dataTypeVal);

    ChannelPeerInfo peerInfo;
    peerInfo.peerName = fdp.ConsumeRandomLengthString(32);
    peerInfo.networkId = fdp.ConsumeRandomLengthString(64);

    ChannelManager::GetInstance().CreateServerChannel(channelName, dataType, peerInfo);
}

void FuzzCreateClientChannel(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    std::string channelName = fdp.ConsumeRandomLengthString(32);
    int32_t dataTypeVal = fdp.ConsumeIntegralInRange<int32_t>(0, 3);
    ChannelDataType dataType = static_cast<ChannelDataType>(dataTypeVal);

    ChannelPeerInfo peerInfo;
    peerInfo.peerName = fdp.ConsumeRandomLengthString(32);
    peerInfo.networkId = fdp.ConsumeRandomLengthString(64);

    ChannelManager::GetInstance().CreateClientChannel(channelName, dataType, peerInfo);
}

void FuzzDeleteChannel(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);
    int32_t channelId = fdp.ConsumeIntegral<int32_t>();
    ChannelManager::GetInstance().DeleteChannel(channelId);
}

void FuzzConnectChannel(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);
    int32_t channelId = fdp.ConsumeIntegral<int32_t>();
    ChannelManager::GetInstance().ConnectChannel(channelId);
}

void FuzzSendBytes(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    int32_t channelId = fdp.ConsumeIntegral<int32_t>();

    std::vector<uint8_t> buffer = fdp.ConsumeBytes<uint8_t>(
        fdp.ConsumeIntegralInRange<size_t>(1, 1024));

    if (!buffer.empty()) {
        auto dataBuffer = std::make_shared<AVTransDataBuffer>(buffer.size());
        std::copy(buffer.begin(), buffer.end(), dataBuffer->Data());
        ChannelManager::GetInstance().SendBytes(channelId, dataBuffer);
    }
}

void FuzzSendMessage(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    int32_t channelId = fdp.ConsumeIntegral<int32_t>();

    std::string msg = fdp.ConsumeRandomLengthString(256);
    if (!msg.empty()) {
        auto dataBuffer = std::make_shared<AVTransDataBuffer>(msg.size());
        std::copy(msg.begin(), msg.end(), dataBuffer->Data());
        ChannelManager::GetInstance().SendMessage(channelId, dataBuffer);
    }
}

void FuzzIsValidChannelId(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);
    int32_t channelId = fdp.ConsumeIntegral<int32_t>();
    ChannelManager::GetInstance().isValidChannelId(channelId);
}

void FuzzGetVersion(const uint8_t* data, size_t size)
{
    ChannelManager::GetInstance().GetVersion();
}

void FuzzClearSendTask(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);
    int32_t channelId = fdp.ConsumeIntegral<int32_t>();
    ChannelManager::GetInstance().ClearSendTask(channelId);
}
} // namespace DistributedCollab
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < OHOS::DistributedCollab::THRESHOLD) {
        return 0;
    }

    OHOS::DistributedCollab::FuzzInit(data, size);
    OHOS::DistributedCollab::FuzzCreateServerChannel(data, size);
    OHOS::DistributedCollab::FuzzCreateClientChannel(data, size);
    OHOS::DistributedCollab::FuzzDeleteChannel(data, size);
    OHOS::DistributedCollab::FuzzConnectChannel(data, size);
    OHOS::DistributedCollab::FuzzSendBytes(data, size);
    OHOS::DistributedCollab::FuzzSendMessage(data, size);
    OHOS::DistributedCollab::FuzzIsValidChannelId(data, size);
    OHOS::DistributedCollab::FuzzGetVersion(data, size);
    OHOS::DistributedCollab::FuzzClearSendTask(data, size);
    return 0;
}
