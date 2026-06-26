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

#include "dinputcheckparam_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <fuzzer/FuzzedDataProvider.h>

#include "input_check_param.h"
#include "prepare_d_input_call_back_stub.h"

namespace OHOS {
namespace DistributedHardware {
namespace DistributedInput {
namespace {
constexpr int32_t MAX_DH_IDS = 5;

class FuzzPrepareCallbackStub final : public PrepareDInputCallbackStub {
public:
    void OnResult(const std::string &devId, const int32_t &status) override
    {
        (void)devId;
        (void)status;
    }
};

class FuzzRegisterCallback final : public RegisterCallback {
public:
    int32_t OnRegisterResult(const std::string &networkId, const std::string &dhId, int32_t status,
        const std::string &data) override
    {
        (void)networkId;
        (void)dhId;
        (void)status;
        (void)data;
        return 0;
    }
};

class FuzzUnregisterCallback final : public UnregisterCallback {
public:
    int32_t OnUnregisterResult(const std::string &networkId, const std::string &dhId, int32_t status,
        const std::string &data) override
    {
        (void)networkId;
        (void)dhId;
        (void)status;
        (void)data;
        return 0;
    }
};

std::vector<std::string> BuildDhIds(FuzzedDataProvider &fdp)
{
    std::vector<std::string> dhIds;
    int32_t count = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_DH_IDS);
    for (int32_t i = 0; i < count; i++) {
        dhIds.push_back(fdp.ConsumeRandomLengthString());
    }
    return dhIds;
}
}

void CheckParamFuzzTest(FuzzedDataProvider &fdp)
{
    std::string deviceId = fdp.ConsumeRandomLengthString();
    std::string srcId = fdp.ConsumeRandomLengthString();
    std::string sinkId = fdp.ConsumeRandomLengthString();
    uint32_t inputTypes = fdp.ConsumeIntegral<uint32_t>();
    bool useNullCallback = fdp.ConsumeBool();

    sptr<IRemoteBroker> callback = nullptr;
    if (!useNullCallback) {
        callback = sptr<IRemoteBroker>(new (std::nothrow) FuzzPrepareCallbackStub());
    }
    std::vector<std::string> dhIds = BuildDhIds(fdp);

    DInputCheckParam::GetInstance().CheckParam(deviceId, callback);
    DInputCheckParam::GetInstance().CheckParam(deviceId, inputTypes, callback);
    DInputCheckParam::GetInstance().CheckParam(srcId, sinkId, inputTypes, callback);
    DInputCheckParam::GetInstance().CheckParam(srcId, sinkId, callback);
    DInputCheckParam::GetInstance().CheckParam(sinkId, dhIds, callback);
    DInputCheckParam::GetInstance().CheckParam(srcId, sinkId, dhIds, callback);
}

void CheckRegisterParamFuzzTest(FuzzedDataProvider &fdp)
{
    std::string devId = fdp.ConsumeRandomLengthString();
    std::string dhId = fdp.ConsumeRandomLengthString();
    std::string parameters = fdp.ConsumeRandomLengthString();
    bool useNullCallback = fdp.ConsumeBool();

    std::shared_ptr<RegisterCallback> regCallback = nullptr;
    if (!useNullCallback) {
        regCallback = std::make_shared<FuzzRegisterCallback>();
    }
    DInputCheckParam::GetInstance().CheckRegisterParam(devId, dhId, parameters, regCallback);
}

void CheckUnregisterParamFuzzTest(FuzzedDataProvider &fdp)
{
    std::string devId = fdp.ConsumeRandomLengthString();
    std::string dhId = fdp.ConsumeRandomLengthString();
    bool useNullCallback = fdp.ConsumeBool();

    std::shared_ptr<UnregisterCallback> unregCallback = nullptr;
    if (!useNullCallback) {
        unregCallback = std::make_shared<FuzzUnregisterCallback>();
    }
    DInputCheckParam::GetInstance().CheckUnregisterParam(devId, dhId, unregCallback);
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
    OHOS::DistributedHardware::DistributedInput::CheckParamFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::CheckRegisterParamFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::CheckUnregisterParamFuzzTest(fdp);
    return 0;
}
