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
#include <new>
#include <string>
#include <vector>

#include <fuzzer/FuzzedDataProvider.h>

#include "constants_dinput.h"
#include "input_check_param.h"
#include "prepare_d_input_call_back_stub.h"

namespace OHOS {
namespace DistributedHardware {
namespace DistributedInput {
namespace {
constexpr int32_t MAX_DH_IDS = 5;
const std::string VALID_DEV_ID = "valid_device_id";
const std::string VALID_DH_ID = "valid_dh_id";
const std::string VALID_PARAMETERS = "{\"device\":\"keyboard\"}";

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

std::string BuildLongString(size_t len)
{
    return std::string(len, 'a');
}

sptr<IRemoteBroker> BuildPrepareCallback()
{
    return sptr<IRemoteBroker>(new (std::nothrow) FuzzPrepareCallbackStub());
}

void CheckSingleDeviceParamCases(const sptr<IRemoteBroker> &validCallback,
    const sptr<IRemoteBroker> &nullCallback, const std::string &longDevId)
{
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, validCallback);
    DInputCheckParam::GetInstance().CheckParam("", validCallback);
    DInputCheckParam::GetInstance().CheckParam(longDevId, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, nullCallback);
}

void CheckInputTypeParamCases(const sptr<IRemoteBroker> &validCallback,
    const sptr<IRemoteBroker> &nullCallback, uint32_t validInputType, uint32_t allInputType,
    uint32_t noneInputType, uint32_t overflowInputType)
{
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, validInputType, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, allInputType, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, noneInputType, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, overflowInputType, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, validInputType, nullCallback);
}

void CheckDevicePairParamCases(const sptr<IRemoteBroker> &validCallback,
    const sptr<IRemoteBroker> &nullCallback, uint32_t validInputType, uint32_t noneInputType)
{
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, VALID_DEV_ID, validInputType, validCallback);
    DInputCheckParam::GetInstance().CheckParam("", VALID_DEV_ID, validInputType, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, "", validInputType, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, VALID_DEV_ID, noneInputType, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, VALID_DEV_ID, validInputType, nullCallback);

    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, VALID_DEV_ID, validCallback);
    DInputCheckParam::GetInstance().CheckParam("", VALID_DEV_ID, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, "", validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, VALID_DEV_ID, nullCallback);
}

void CheckDhIdVectorParamCases(const sptr<IRemoteBroker> &validCallback,
    const sptr<IRemoteBroker> &nullCallback, const std::vector<std::string> &validDhIds,
    const std::vector<std::string> &emptyDhIds, const std::vector<std::string> &invalidDhIds)
{
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, validDhIds, validCallback);
    DInputCheckParam::GetInstance().CheckParam("", validDhIds, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, emptyDhIds, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, invalidDhIds, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, validDhIds, nullCallback);

    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, VALID_DEV_ID, validDhIds, validCallback);
    DInputCheckParam::GetInstance().CheckParam("", VALID_DEV_ID, validDhIds, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, "", validDhIds, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, VALID_DEV_ID, emptyDhIds, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, VALID_DEV_ID, invalidDhIds, validCallback);
    DInputCheckParam::GetInstance().CheckParam(VALID_DEV_ID, VALID_DEV_ID, validDhIds, nullCallback);
}

void CheckRandomParamCases(FuzzedDataProvider &fdp)
{
    std::string deviceId = fdp.ConsumeRandomLengthString();
    std::string srcId = fdp.ConsumeRandomLengthString();
    std::string sinkId = fdp.ConsumeRandomLengthString();
    uint32_t inputTypes = fdp.ConsumeIntegral<uint32_t>();
    bool useNullCallback = fdp.ConsumeBool();

    sptr<IRemoteBroker> callback = nullptr;
    if (!useNullCallback) {
        callback = BuildPrepareCallback();
    }
    std::vector<std::string> dhIds = BuildDhIds(fdp);

    DInputCheckParam::GetInstance().CheckParam(deviceId, callback);
    DInputCheckParam::GetInstance().CheckParam(deviceId, inputTypes, callback);
    DInputCheckParam::GetInstance().CheckParam(srcId, sinkId, inputTypes, callback);
    DInputCheckParam::GetInstance().CheckParam(srcId, sinkId, callback);
    DInputCheckParam::GetInstance().CheckParam(sinkId, dhIds, callback);
    DInputCheckParam::GetInstance().CheckParam(srcId, sinkId, dhIds, callback);
}
}

void CheckParamFuzzTest(FuzzedDataProvider &fdp)
{
    sptr<IRemoteBroker> validCallback = BuildPrepareCallback();
    sptr<IRemoteBroker> nullCallback = nullptr;
    std::string longDevId = BuildLongString(DEV_ID_LENGTH_MAX + 1);
    std::string longDhId = BuildLongString(DH_ID_LENGTH_MAX + 1);
    std::vector<std::string> validDhIds = { VALID_DH_ID, "valid_dh_id_two" };
    std::vector<std::string> emptyDhIds;
    std::vector<std::string> invalidDhIds = { longDhId };
    uint32_t validInputType = static_cast<uint32_t>(DInputDeviceType::MOUSE);
    uint32_t allInputType = static_cast<uint32_t>(DInputDeviceType::ALL);
    uint32_t noneInputType = static_cast<uint32_t>(DInputDeviceType::NONE);
    uint32_t overflowInputType = static_cast<uint32_t>(DInputDeviceType::ALL) + 1;

    CheckSingleDeviceParamCases(validCallback, nullCallback, longDevId);
    CheckInputTypeParamCases(validCallback, nullCallback, validInputType, allInputType, noneInputType,
        overflowInputType);
    CheckDevicePairParamCases(validCallback, nullCallback, validInputType, noneInputType);
    CheckDhIdVectorParamCases(validCallback, nullCallback, validDhIds, emptyDhIds, invalidDhIds);
    CheckRandomParamCases(fdp);
}

void CheckRegisterParamFuzzTest(FuzzedDataProvider &fdp)
{
    std::shared_ptr<RegisterCallback> validCallback = std::make_shared<FuzzRegisterCallback>();
    std::shared_ptr<RegisterCallback> nullCallback = nullptr;
    std::string longDevId = BuildLongString(DEV_ID_LENGTH_MAX + 1);
    std::string longDhId = BuildLongString(DH_ID_LENGTH_MAX + 1);

    DInputCheckParam::GetInstance().CheckRegisterParam(VALID_DEV_ID, VALID_DH_ID, VALID_PARAMETERS, validCallback);
    DInputCheckParam::GetInstance().CheckRegisterParam("", VALID_DH_ID, VALID_PARAMETERS, validCallback);
    DInputCheckParam::GetInstance().CheckRegisterParam(longDevId, VALID_DH_ID, VALID_PARAMETERS, validCallback);
    DInputCheckParam::GetInstance().CheckRegisterParam(VALID_DEV_ID, "", VALID_PARAMETERS, validCallback);
    DInputCheckParam::GetInstance().CheckRegisterParam(VALID_DEV_ID, longDhId, VALID_PARAMETERS, validCallback);
    DInputCheckParam::GetInstance().CheckRegisterParam(VALID_DEV_ID, VALID_DH_ID, "", validCallback);
    DInputCheckParam::GetInstance().CheckRegisterParam(VALID_DEV_ID, VALID_DH_ID, VALID_PARAMETERS, nullCallback);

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
    std::shared_ptr<UnregisterCallback> validCallback = std::make_shared<FuzzUnregisterCallback>();
    std::shared_ptr<UnregisterCallback> nullCallback = nullptr;
    std::string longDevId = BuildLongString(DEV_ID_LENGTH_MAX + 1);
    std::string longDhId = BuildLongString(DH_ID_LENGTH_MAX + 1);

    DInputCheckParam::GetInstance().CheckUnregisterParam(VALID_DEV_ID, VALID_DH_ID, validCallback);
    DInputCheckParam::GetInstance().CheckUnregisterParam("", VALID_DH_ID, validCallback);
    DInputCheckParam::GetInstance().CheckUnregisterParam(longDevId, VALID_DH_ID, validCallback);
    DInputCheckParam::GetInstance().CheckUnregisterParam(VALID_DEV_ID, "", validCallback);
    DInputCheckParam::GetInstance().CheckUnregisterParam(VALID_DEV_ID, longDhId, validCallback);
    DInputCheckParam::GetInstance().CheckUnregisterParam(VALID_DEV_ID, VALID_DH_ID, nullCallback);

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
