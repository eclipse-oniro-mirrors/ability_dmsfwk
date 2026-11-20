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

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include <fuzzer/FuzzedDataProvider.h>

#include "channel_manager.h"
#include "av_trans_data_buffer.h"
#include "channel_common_definition.h"

namespace OHOS {
namespace DistributedCollab {
namespace {
constexpr size_t THRESHOLD = 10;
constexpr size_t OWNER_NAME_MAX_LENGTH = 64;
constexpr size_t CHANNEL_NAME_MAX_LENGTH = 32;
constexpr size_t PEER_NAME_MAX_LENGTH = 32;
constexpr size_t NETWORK_ID_MAX_LENGTH = 64;
constexpr size_t MESSAGE_MAX_LENGTH = 256;
constexpr size_t BUFFER_MAX_SIZE = 1024;
constexpr int32_t MIN_DATA_TYPE_VALUE = 0;
constexpr int32_t MAX_DATA_TYPE_VALUE = 3;
}

void FuzzInit(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);
    std::string ownerName =
        fdp.ConsumeRandomLengthString(OWNER_NAME_MAX_LENGTH);
    ChannelManager::GetInstance().Init(ownerName);
}

void FuzzCreateServerChannel(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    std::string channelName =
        fdp.ConsumeRandomLengthString(CHANNEL_NAME_MAX_LENGTH);
    int32_t dataTypeVal = fdp.ConsumeIntegralInRange<int32_t>(
        MIN_DATA_TYPE_VALUE, MAX_DATA_TYPE_VALUE);
    ChannelDataType dataType = static_cast<ChannelDataType>(dataTypeVal);

    ChannelPeerInfo peerInfo;
    peerInfo.peerName =
        fdp.ConsumeRandomLengthString(PEER_NAME_MAX_LENGTH);
    peerInfo.networkId =
        fdp.ConsumeRandomLengthString(NETWORK_ID_MAX_LENGTH);

    ChannelManager::GetInstance().CreateServerChannel(
        channelName, dataType, peerInfo);
}

void FuzzCreateClientChannel(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    std::string channelName =
        fdp.ConsumeRandomLengthString(CHANNEL_NAME_MAX_LENGTH);
    int32_t dataTypeVal = fdp.ConsumeIntegralInRange<int32_t>(
        MIN_DATA_TYPE_VALUE, MAX_DATA_TYPE_VALUE);
    ChannelDataType dataType = static_cast<ChannelDataType>(dataTypeVal);

    ChannelPeerInfo peerInfo;
    peerInfo.peerName =
        fdp.ConsumeRandomLengthString(PEER_NAME_MAX_LENGTH);
    peerInfo.networkId =
        fdp.ConsumeRandomLengthString(NETWORK_ID_MAX_LENGTH);

    ChannelManager::GetInstance().CreateClientChannel(
        channelName, dataType, peerInfo);
}

void FuzzDeleteChannel(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);
    int32_t channelId = fdp.ConsumeIntegral<int32_t>();
    ChannelManager::GetInstance().DeleteChannel(channelId);