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

#include "dinpututilstool_fuzzer.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include <fuzzer/FuzzedDataProvider.h>

#include "nlohmann/json.hpp"

#include "dinput_utils_tool.h"

namespace OHOS {
namespace DistributedHardware {
namespace DistributedInput {
namespace {
const std::array<std::string, 12> JSON_KEYS = {
    "devId", "dhId", "type", "code", "value", "descriptor", "classes",
    "physicalPath", "deviceName", "key", "data", "nonExistKey"
};
}

void JsonValidatorFuzzTest(FuzzedDataProvider &fdp)
{
    std::string jsonStr = fdp.ConsumeRandomLengthString();
    nlohmann::json jsonObj = nlohmann::json::parse(jsonStr, nullptr, false);
    std::string key = fdp.PickValueInArray(JSON_KEYS);

    IsBoolean(jsonObj, key);
    IsString(jsonObj, key);
    IsInt32(jsonObj, key);
    IsInt64(jsonObj, key);
    IsUInt16(jsonObj, key);
    IsUInt32(jsonObj, key);
    IsUInt64(jsonObj, key);
    IsArray(jsonObj, key);
}

void SetAnonyIdFuzzTest(FuzzedDataProvider &fdp)
{
    std::string message = fdp.ConsumeRandomLengthString();
    SetAnonyId(message);
}

void GetNodeDescFuzzTest(FuzzedDataProvider &fdp)
{
    std::string parameters = fdp.ConsumeRandomLengthString();
    GetNodeDesc(parameters);
}

void AnonyStringFuzzTest(FuzzedDataProvider &fdp)
{
    std::string value = fdp.ConsumeRandomLengthString();
    GetAnonyString(value);
    int32_t intValue = fdp.ConsumeIntegral<int32_t>();
    GetAnonyInt32(intValue);
}

void Sha256FuzzTest(FuzzedDataProvider &fdp)
{
    std::string value = fdp.ConsumeRandomLengthString();
    Sha256(value);
}

void SplitStringFuzzTest(FuzzedDataProvider &fdp)
{
    char split = fdp.ConsumeIntegral<char>();
    std::string str = fdp.ConsumeRandomLengthString();
    std::vector<std::string> vecStr;
    SplitStringToVector(str, split, vecStr);
}

void DhIdStringFuzzTest(FuzzedDataProvider &fdp)
{
    std::string dhIdsString = fdp.ConsumeRandomLengthString();
    std::vector<std::string> dhIdsVec = SplitDhIdString(dhIdsString);
    JointDhIds(dhIdsVec);
    GetString(dhIdsVec);
}

void GetUUIDBySoftBusFuzzTest(FuzzedDataProvider &fdp)
{
    std::string networkId = fdp.ConsumeRandomLengthString();
    GetUUIDBySoftBus(networkId);
}

void CloseFdFuzzTest(FuzzedDataProvider &fdp)
{
    int fd = fdp.ConsumeIntegral<int>();
    CloseFd(fd);
}

void BitIsSetFuzzTest(FuzzedDataProvider &fdp)
{
    constexpr int arrayLen = 8;
    unsigned long array[arrayLen] = { 0 };
    for (int i = 0; i < arrayLen; i++) {
        array[i] = fdp.ConsumeIntegral<unsigned long>();
    }
    int bit = fdp.ConsumeIntegralInRange<int>(0, arrayLen * static_cast<int>(sizeof(unsigned long) * 8) - 1);
    BitIsSet(array, bit);
}

void MiscToolFuzzTest(FuzzedDataProvider &fdp)
{
    (void)fdp;
    GetLocalDeviceInfo();
    GetLocalNetworkId();
    GetCurrentTimeUs();
    ConvertErrNo();
}

void DeviceScanFuzzTest(FuzzedDataProvider &fdp)
{
    std::string dirName = fdp.ConsumeRandomLengthString();
    std::vector<std::string> vecInputDevPath;
    ScanInputDevicesPath(dirName, vecInputDevPath);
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
    OHOS::DistributedHardware::DistributedInput::JsonValidatorFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::SetAnonyIdFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::GetNodeDescFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::AnonyStringFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::Sha256FuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::SplitStringFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::DhIdStringFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::GetUUIDBySoftBusFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::CloseFdFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::BitIsSetFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::MiscToolFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::DeviceScanFuzzTest(fdp);
    return 0;
}
