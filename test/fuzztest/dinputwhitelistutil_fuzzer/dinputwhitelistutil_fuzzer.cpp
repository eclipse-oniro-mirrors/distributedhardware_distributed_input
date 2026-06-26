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

#include "dinputwhitelistutil_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

#include <fuzzer/FuzzedDataProvider.h>

#include "constants_dinput.h"
#include "white_list_util.h"

namespace OHOS {
namespace DistributedHardware {
namespace DistributedInput {
namespace {
constexpr int32_t MAX_KEY_CODES = 8;
constexpr int32_t MAX_COMB_KEYS = 6;
constexpr int32_t MAX_WHITE_LIST_ITEMS = 4;
constexpr int32_t MAX_PRESSED_KEYS = 6;

TYPE_WHITE_LIST_VEC BuildWhiteListVec(FuzzedDataProvider &fdp)
{
    TYPE_WHITE_LIST_VEC vecWhiteList;
    int32_t itemCount = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_WHITE_LIST_ITEMS);
    for (int32_t i = 0; i < itemCount; i++) {
        TYPE_COMBINATION_KEY_VEC combKeys;
        int32_t combCount = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_COMB_KEYS);
        for (int32_t j = 0; j < combCount; j++) {
            TYPE_KEY_CODE_VEC keyCodes;
            int32_t keyCount = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_KEY_CODES);
            for (int32_t k = 0; k < keyCount; k++) {
                keyCodes.push_back(fdp.ConsumeIntegral<int32_t>());
            }
            combKeys.push_back(keyCodes);
        }
        vecWhiteList.push_back(combKeys);
    }
    return vecWhiteList;
}
}

void SyncAndGetWhiteListFuzzTest(FuzzedDataProvider &fdp)
{
    std::string deviceId = fdp.ConsumeRandomLengthString();
    TYPE_WHITE_LIST_VEC vecWhiteList = BuildWhiteListVec(fdp);
    WhiteListUtil::GetInstance().SyncWhiteList(deviceId, vecWhiteList);

    TYPE_WHITE_LIST_VEC outVec;
    WhiteListUtil::GetInstance().GetWhiteList(deviceId, outVec);
}

void IsNeedFilterOutFuzzTest(FuzzedDataProvider &fdp)
{
    std::string deviceId = fdp.ConsumeRandomLengthString();
    BusinessEvent event;
    int32_t pressedCount = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_PRESSED_KEYS);
    for (int32_t i = 0; i < pressedCount; i++) {
        event.pressedKeys.push_back(fdp.ConsumeIntegral<int32_t>());
    }
    event.keyCode = fdp.ConsumeIntegral<int32_t>();
    event.keyAction = fdp.ConsumeIntegral<int32_t>();
    WhiteListUtil::GetInstance().IsNeedFilterOut(deviceId, event);
}

void ClearWhiteListFuzzTest(FuzzedDataProvider &fdp)
{
    std::string deviceId = fdp.ConsumeRandomLengthString();
    WhiteListUtil::GetInstance().ClearWhiteList(deviceId);
    WhiteListUtil::GetInstance().ClearWhiteList();
}

void LineParseFuzzTest(FuzzedDataProvider &fdp)
{
    std::string line = fdp.ConsumeRandomLengthString();
    WhiteListUtil::GetInstance().IsValidLine(line);
    WhiteListUtil::GetInstance().CheckIsNumber(line);

    std::string combLine = line;
    TYPE_KEY_CODE_VEC vecKeyCode;
    TYPE_COMBINATION_KEY_VEC vecCombinationKey;
    WhiteListUtil::GetInstance().SplitCombinationKey(combLine, vecKeyCode, vecCombinationKey);

    std::string column = fdp.ConsumeRandomLengthString();
    TYPE_KEY_CODE_VEC vecKeyCodeTwo;
    TYPE_COMBINATION_KEY_VEC vecCombinationKeyTwo;
    WhiteListUtil::GetInstance().ReadLineDataStepOne(column, vecKeyCodeTwo, vecCombinationKeyTwo);
}

void BusinessEventHashFuzzTest(FuzzedDataProvider &fdp)
{
    BusinessEvent event;
    int32_t pressedCount = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_PRESSED_KEYS);
    for (int32_t i = 0; i < pressedCount; i++) {
        event.pressedKeys.push_back(fdp.ConsumeIntegral<int32_t>());
    }
    event.keyCode = fdp.ConsumeIntegral<int32_t>();
    event.keyAction = fdp.ConsumeIntegral<int32_t>();
    WhiteListUtil::GetInstance().GetBusinessEventHash(event);
}

void CombKeysHashFuzzTest(FuzzedDataProvider &fdp)
{
    TYPE_COMBINATION_KEY_VEC combKeys;
    int32_t combCount = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_COMB_KEYS);
    for (int32_t j = 0; j < combCount; j++) {
        TYPE_KEY_CODE_VEC keyCodes;
        int32_t keyCount = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_KEY_CODES);
        for (int32_t k = 0; k < keyCount; k++) {
            keyCodes.push_back(fdp.ConsumeIntegral<int32_t>());
        }
        combKeys.push_back(keyCodes);
    }
    std::unordered_set<std::string> targetSet;
    WhiteListUtil::GetInstance().GetCombKeysHash(combKeys, targetSet);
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
    OHOS::DistributedHardware::DistributedInput::SyncAndGetWhiteListFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::IsNeedFilterOutFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::LineParseFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::BusinessEventHashFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::CombKeysHashFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::ClearWhiteListFuzzTest(fdp);
    return 0;
}
