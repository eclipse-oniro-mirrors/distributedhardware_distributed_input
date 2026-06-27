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
#include <fcntl.h>
#include <string>
#include <unistd.h>
#include <vector>

#include <fuzzer/FuzzedDataProvider.h>

#include "nlohmann/json.hpp"

#include "constants_dinput.h"
#include "dinput_softbus_define.h"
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
    nlohmann::json validJson = {
        { "boolKey", true },
        { "stringKey", "value" },
        { "int32Key", static_cast<int32_t>(123) },
        { "int64Key", static_cast<int64_t>(123456789) },
        { "uint16Key", static_cast<uint16_t>(123) },
        { "uint32Key", static_cast<uint32_t>(123456) },
        { "uint64Key", static_cast<uint64_t>(123456789) },
        { "arrayKey", nlohmann::json::array({1, 2, 3}) },
    };
    IsBoolean(validJson, "boolKey");
    IsString(validJson, "stringKey");
    IsInt32(validJson, "int32Key");
    IsInt64(validJson, "int64Key");
    IsUInt16(validJson, "uint16Key");
    IsUInt32(validJson, "uint32Key");
    IsUInt64(validJson, "uint64Key");
    IsArray(validJson, "arrayKey");
    IsString(validJson, "notExistKey");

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
    nlohmann::json jsonObj;
    jsonObj[DINPUT_SOFTBUS_KEY_DEVICE_ID] = "device_id_for_fuzz";
    jsonObj[DESCRIPTOR] = "descriptor_for_fuzz";
    jsonObj[DINPUT_SOFTBUS_KEY_INPUT_DATA] = "input_data_for_fuzz";
    jsonObj[DINPUT_SOFTBUS_KEY_VECTOR_DHID] = "dhid_one.dhid_two.dhid_three";
    jsonObj[DINPUT_SOFTBUS_KEY_SRC_DEV_ID] = "source_device_for_fuzz";
    jsonObj[DINPUT_SOFTBUS_KEY_SINK_DEV_ID] = "sink_device_for_fuzz";
    SetAnonyId(jsonObj.dump());

    std::string message = fdp.ConsumeRandomLengthString();
    SetAnonyId(message);
}

void GetNodeDescFuzzTest(FuzzedDataProvider &fdp)
{
    nlohmann::json inputDeviceJson = {
        { DEVICE_NAME, "fuzz_device" },
        { PHYSICAL_PATH, "/dev/input/event_fuzz" },
        { CLASSES, static_cast<int32_t>(INPUT_DEVICE_CLASS_KEYBOARD) },
    };
    GetNodeDesc(inputDeviceJson.dump());

    std::string parameters = fdp.ConsumeRandomLengthString();
    GetNodeDesc(parameters);
}

void AnonyStringFuzzTest(FuzzedDataProvider &fdp)
{
    GetAnonyString("");
    GetAnonyString("a");
    GetAnonyString("ab");
    GetAnonyString("abc");
    GetAnonyString("short_id");
    GetAnonyString("this_is_a_long_identifier_for_fuzz");
    GetAnonyInt32(0);
    GetAnonyInt32(-1);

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
    std::vector<std::string> stableVec;
    SplitStringToVector("alpha.beta..gamma", '.', stableVec);
    SplitStringToVector("single", '.', stableVec);

    char split = fdp.ConsumeIntegral<char>();
    std::string str = fdp.ConsumeRandomLengthString();
    std::vector<std::string> vecStr;
    SplitStringToVector(str, split, vecStr);
}

void DhIdStringFuzzTest(FuzzedDataProvider &fdp)
{
    std::vector<std::string> stableDhIds = { "dhid_one", "dhid_two", "dhid_three" };
    JointDhIds(stableDhIds);
    GetString(stableDhIds);
    SplitDhIdString("dhid_one.dhid_two.dhid_three");

    std::string dhIdsString = fdp.ConsumeRandomLengthString();
    std::vector<std::string> dhIdsVec = SplitDhIdString(dhIdsString);
    JointDhIds(dhIdsVec);
    GetString(dhIdsVec);
}

void GetUUIDBySoftBusFuzzTest(FuzzedDataProvider &fdp)
{
    (void)fdp;
    GetUUIDBySoftBus("");
}

void CloseFdFuzzTest(FuzzedDataProvider &fdp)
{
    (void)fdp;
    int invalidFd = -1;
    CloseFd(invalidFd);

    int fd = open("/dev/null", O_RDONLY | O_CLOEXEC);
    if (fd >= 0) {
        CloseFd(fd);
    }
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
    GetCurrentTimeUs();
    ConvertErrNo();
}

void DeviceScanFuzzTest(FuzzedDataProvider &fdp)
{
    std::vector<std::string> stableInputDevPath;
    ScanInputDevicesPath("/proc/self/fd", stableInputDevPath);
    ScanInputDevicesPath("/path/not/exist/for/fuzz", stableInputDevPath);

    std::string dirName = fdp.ConsumeRandomLengthString();
    std::vector<std::string> vecInputDevPath;
    ScanInputDevicesPath(dirName, vecInputDevPath);

    ResetVirtualDevicePressedKeys({});
    ResetVirtualDevicePressedKeys({"/path/not/exist/for/fuzz"});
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
