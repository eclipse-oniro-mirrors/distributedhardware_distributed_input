/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "dinputcontext_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <string>

#include <fuzzer/FuzzedDataProvider.h>

#include "dinput_context.h"
#include "i_dinput_context.h"

namespace OHOS {
namespace DistributedHardware {
namespace DistributedInput {
namespace {
const std::string STABLE_DEVICE_ID = "stable_device_for_fuzz";
const std::string STABLE_UUID = "stable_uuid_for_fuzz";

SinkScreenInfo BuildSinkScreenInfo(FuzzedDataProvider &fdp)
{
    SinkScreenInfo sinkScreenInfo;
    sinkScreenInfo.sinkShowWidth = fdp.ConsumeIntegral<uint32_t>();
    sinkScreenInfo.sinkShowHeight = fdp.ConsumeIntegral<uint32_t>();
    sinkScreenInfo.sinkPhyWidth = fdp.ConsumeIntegral<uint32_t>();
    sinkScreenInfo.sinkPhyHeight = fdp.ConsumeIntegral<uint32_t>();
    sinkScreenInfo.sinkWinShowX = fdp.ConsumeIntegral<uint32_t>();
    sinkScreenInfo.sinkWinShowY = fdp.ConsumeIntegral<uint32_t>();
    sinkScreenInfo.sinkProjShowWidth = fdp.ConsumeIntegral<uint32_t>();
    sinkScreenInfo.sinkProjShowHeight = fdp.ConsumeIntegral<uint32_t>();
    sinkScreenInfo.srcScreenInfo.sourcePhyWidth = fdp.ConsumeIntegral<uint32_t>();
    sinkScreenInfo.srcScreenInfo.sourcePhyHeight = fdp.ConsumeIntegral<uint32_t>();
    return sinkScreenInfo;
}

SrcScreenInfo BuildSrcScreenInfo(FuzzedDataProvider &fdp)
{
    SrcScreenInfo srcScreenInfo;
    srcScreenInfo.devId = fdp.ConsumeRandomLengthString();
    srcScreenInfo.uuid = fdp.ConsumeRandomLengthString();
    srcScreenInfo.sessionId = fdp.ConsumeIntegral<int32_t>();
    srcScreenInfo.sourceWinId = fdp.ConsumeIntegral<uint64_t>();
    srcScreenInfo.sourceWinWidth = fdp.ConsumeIntegral<uint32_t>();
    srcScreenInfo.sourceWinHeight = fdp.ConsumeIntegral<uint32_t>();
    srcScreenInfo.sourcePhyId = fdp.ConsumeRandomLengthString();
    srcScreenInfo.sourcePhyFd = fdp.ConsumeIntegral<uint32_t>();
    srcScreenInfo.sourcePhyWidth = fdp.ConsumeIntegral<uint32_t>();
    srcScreenInfo.sourcePhyHeight = fdp.ConsumeIntegral<uint32_t>();
    return srcScreenInfo;
}

SinkScreenInfo BuildValidSinkScreenInfo()
{
    SinkScreenInfo sinkScreenInfo;
    sinkScreenInfo.sinkShowWidth = 1920;
    sinkScreenInfo.sinkShowHeight = 1080;
    sinkScreenInfo.sinkPhyWidth = 1920;
    sinkScreenInfo.sinkPhyHeight = 1080;
    sinkScreenInfo.sinkWinShowX = 100;
    sinkScreenInfo.sinkWinShowY = 50;
    sinkScreenInfo.sinkProjShowWidth = 960;
    sinkScreenInfo.sinkProjShowHeight = 540;
    sinkScreenInfo.srcScreenInfo.devId = "source_dev_for_fuzz";
    sinkScreenInfo.srcScreenInfo.uuid = STABLE_UUID;
    sinkScreenInfo.srcScreenInfo.sessionId = 1;
    sinkScreenInfo.srcScreenInfo.sourcePhyWidth = 960;
    sinkScreenInfo.srcScreenInfo.sourcePhyHeight = 540;
    return sinkScreenInfo;
}

SinkScreenInfo BuildInvalidSinkScreenInfo()
{
    SinkScreenInfo sinkScreenInfo;
    sinkScreenInfo.sinkShowWidth = 0;
    sinkScreenInfo.sinkShowHeight = 0;
    sinkScreenInfo.sinkPhyWidth = 0;
    sinkScreenInfo.sinkPhyHeight = 0;
    sinkScreenInfo.sinkProjShowWidth = 0;
    sinkScreenInfo.sinkProjShowHeight = 0;
    return sinkScreenInfo;
}
}

void SinkScreenInfoFuzzTest(FuzzedDataProvider &fdp)
{
    std::string stableKey = DInputContext::GetInstance().GetScreenInfoKey(STABLE_DEVICE_ID, 1);
    DInputContext::GetInstance().UpdateSinkScreenInfo(stableKey, BuildValidSinkScreenInfo());
    DInputContext::GetInstance().GetSinkScreenInfo(stableKey);
    DInputContext::GetInstance().UpdateSinkScreenInfo(stableKey, BuildValidSinkScreenInfo());
    DInputContext::GetInstance().UpdateSinkScreenInfo(stableKey, BuildInvalidSinkScreenInfo());
    DInputContext::GetInstance().GetAllSinkScreenInfo();

    std::string devId = fdp.ConsumeRandomLengthString();
    uint64_t sourceWinId = fdp.ConsumeIntegral<uint64_t>();
    std::string screenInfoKey = DInputContext::GetInstance().GetScreenInfoKey(devId, sourceWinId);

    // Update before the key exists exercises the not-exist branch.
    SinkScreenInfo sinkScreenInfo = BuildSinkScreenInfo(fdp);
    DInputContext::GetInstance().UpdateSinkScreenInfo(screenInfoKey, sinkScreenInfo);

    // GetSinkScreenInfo auto-creates the key, so the next update reaches CalculateTransformInfo.
    DInputContext::GetInstance().GetSinkScreenInfo(screenInfoKey);
    DInputContext::GetInstance().UpdateSinkScreenInfo(screenInfoKey, sinkScreenInfo);
    DInputContext::GetInstance().GetAllSinkScreenInfo();
    DInputContext::GetInstance().RemoveSinkScreenInfo(screenInfoKey);
}

void SrcScreenInfoFuzzTest(FuzzedDataProvider &fdp)
{
    std::string stableKey = DInputContext::GetInstance().GetScreenInfoKey(STABLE_DEVICE_ID, 2);
    SrcScreenInfo stableSrcScreenInfo;
    stableSrcScreenInfo.devId = STABLE_DEVICE_ID;
    stableSrcScreenInfo.uuid = STABLE_UUID;
    stableSrcScreenInfo.sessionId = 1;
    stableSrcScreenInfo.sourceWinId = 2;
    DInputContext::GetInstance().UpdateSrcScreenInfo(stableKey, stableSrcScreenInfo);
    DInputContext::GetInstance().GetSrcScreenInfo(stableKey);
    DInputContext::GetInstance().UpdateSrcScreenInfo(stableKey, stableSrcScreenInfo);

    std::string devId = fdp.ConsumeRandomLengthString();
    uint64_t sourceWinId = fdp.ConsumeIntegral<uint64_t>();
    std::string screenInfoKey = DInputContext::GetInstance().GetScreenInfoKey(devId, sourceWinId);

    SrcScreenInfo srcScreenInfo = BuildSrcScreenInfo(fdp);
    DInputContext::GetInstance().UpdateSrcScreenInfo(screenInfoKey, srcScreenInfo);

    DInputContext::GetInstance().GetSrcScreenInfo(screenInfoKey);
    DInputContext::GetInstance().UpdateSrcScreenInfo(screenInfoKey, srcScreenInfo);
    DInputContext::GetInstance().CleanExceptionalInfo(srcScreenInfo);
    DInputContext::GetInstance().RemoveSrcScreenInfo(screenInfoKey);
}

void CleanExceptionalInfoFuzzTest(FuzzedDataProvider &fdp)
{
    std::string firstKey = DInputContext::GetInstance().GetScreenInfoKey("sink_device_one", 10);
    std::string secondKey = DInputContext::GetInstance().GetScreenInfoKey("sink_device_two", 20);
    DInputContext::GetInstance().GetSinkScreenInfo(firstKey);
    DInputContext::GetInstance().GetSinkScreenInfo(secondKey);

    SinkScreenInfo firstSinkInfo = BuildValidSinkScreenInfo();
    firstSinkInfo.srcScreenInfo.uuid = STABLE_UUID;
    firstSinkInfo.srcScreenInfo.sessionId = 1;
    SinkScreenInfo secondSinkInfo = BuildValidSinkScreenInfo();
    secondSinkInfo.srcScreenInfo.uuid = fdp.ConsumeBool() ? STABLE_UUID : "other_uuid_for_fuzz";
    secondSinkInfo.srcScreenInfo.sessionId = 2;
    DInputContext::GetInstance().UpdateSinkScreenInfo(firstKey, firstSinkInfo);
    DInputContext::GetInstance().UpdateSinkScreenInfo(secondKey, secondSinkInfo);

    SrcScreenInfo srcScreenInfo;
    srcScreenInfo.uuid = STABLE_UUID;
    srcScreenInfo.sessionId = 3;
    DInputContext::GetInstance().CleanExceptionalInfo(srcScreenInfo);
    DInputContext::GetInstance().RemoveSinkScreenInfo(firstKey);
    DInputContext::GetInstance().RemoveSinkScreenInfo(secondKey);
}

void LocalTouchScreenInfoFuzzTest(FuzzedDataProvider &fdp)
{
    LocalTouchScreenInfo localTouchScreenInfo;
    localTouchScreenInfo.sinkShowWidth = fdp.ConsumeIntegral<uint32_t>();
    localTouchScreenInfo.sinkShowHeight = fdp.ConsumeIntegral<uint32_t>();
    localTouchScreenInfo.sinkPhyWidth = fdp.ConsumeIntegral<uint32_t>();
    localTouchScreenInfo.sinkPhyHeight = fdp.ConsumeIntegral<uint32_t>();
    localTouchScreenInfo.localAbsInfo.absXMin = fdp.ConsumeIntegral<int32_t>();
    localTouchScreenInfo.localAbsInfo.absXMax = fdp.ConsumeIntegral<int32_t>();
    localTouchScreenInfo.localAbsInfo.absYMin = fdp.ConsumeIntegral<int32_t>();
    localTouchScreenInfo.localAbsInfo.absYMax = fdp.ConsumeIntegral<int32_t>();
    DInputContext::GetInstance().SetLocalTouchScreenInfo(localTouchScreenInfo);
    DInputContext::GetInstance().GetLocalTouchScreenInfo();
}

void RemoteObjectFuzzTest(FuzzedDataProvider &fdp)
{
    int32_t saId = fdp.ConsumeIntegral<int32_t>();
    DInputContext::GetInstance().AddRemoteObject(saId, nullptr);
    DInputContext::GetInstance().GetRemoteObject(saId);
    DInputContext::GetInstance().RemoveRemoteObject(saId);
}
} // namespace DistributedInput
} // namespace DistributedHardware
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if ((data == nullptr) || (size == 0)) {
        return 0;
    }
    FuzzedDataProvider fdp(data, size);
    OHOS::DistributedHardware::DistributedInput::SinkScreenInfoFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::SrcScreenInfoFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::CleanExceptionalInfoFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::LocalTouchScreenInfoFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::RemoteObjectFuzzTest(fdp);
    return 0;
}
