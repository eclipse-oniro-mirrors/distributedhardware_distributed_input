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
}

void SinkScreenInfoFuzzTest(FuzzedDataProvider &fdp)
{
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
    OHOS::DistributedHardware::DistributedInput::LocalTouchScreenInfoFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::RemoteObjectFuzzTest(fdp);
    return 0;
}
