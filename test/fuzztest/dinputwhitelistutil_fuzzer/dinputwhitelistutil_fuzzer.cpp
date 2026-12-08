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
#include "dinput_utils_tool.h"
#include "white_list_util.h"

namespace OHOS {
namespace DistributedHardware {
namespace DistributedInput {
DevInfo GetLocalDeviceInfo()
{
    return DevInfo { "", "", 0 };
}

std::string GetAnonyString(const std::string &value)
{
    return value;
}

namespace {
constexpr int32_t MAX_KEY_CODES = 2;
constexpr int32_t MAX_COMB_KEYS = 3;
constexpr int32_t MAX_WHITE_LIST_ITEMS = 2;
constexpr int32_t MAX_PRESSED_KEYS = 6;
const std::string STABLE_DEVICE_ID = "white_list_device_for_fuzz";
const std::string ALT_DEVICE_ID = "white_list_alt_device_for_fuzz";
constexpr int32_t FIRST_PRESSED_KEY = 1;
constexpr int32_t SECOND_PRESSED_KEY = 2;
constexpr int32_t MATCHED_KEY_CODE = 3;
constexpr int32_t MATCHED_KEY_ACTION = 1;
constexpr int32_t SECOND_WHITE_LIST_PRESSED_KEY = 4;
constexpr int32_t SECOND_WHITE_LIST_KEY_CODE = 5;
constexpr int32_t SECOND_WHITE_LIST_KEY_ACTION = 0;
constexpr int32_t UNMATCHED_PRESSED_KEY = 9;
constexpr int32_t UNMATCHED_KEY_CODE = 8;
constexpr int32_t UNMATCHED_KEY_ACTION = 7;
constexpr size_t OVER_LENGTH_LINE_SIZE = 101;

TYPE_WHITE_LIST_VEC BuildStableWhiteListVec()
{
    return TYPE_WHITE_LIST_VEC {
        TYPE_COMBINATION_KEY_VEC {
            TYPE_KEY_CODE_VEC { FIRST_PRESSED_KEY, SECOND_PRESSED_KEY },
            TYPE_KEY_CODE_VEC { MATCHED_KEY_CODE },
            TYPE_KEY_CODE_VEC { MATCHED_KEY_ACTION },
        },
        TYPE_COMBINATION_KEY_VEC {
            TYPE_KEY_CODE_VEC { SECOND_WHITE_LIST_PRESSED_KEY },
            TYPE_KEY_CODE_VEC { SECOND_WHITE_LIST_KEY_CODE },
            TYPE_KEY_CODE_VEC { SECOND_WHITE_LIST_KEY_ACTION },
        },
    };
}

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

std::string PickDeviceId(FuzzedDataProvider &fdp)
{
    return fdp.ConsumeBool() ? STABLE_DEVICE_ID : ALT_DEVICE_ID;
}

void ResetWhiteListState()
{
    WhiteListUtil::GetInstance().ClearWhiteList();
    WhiteListUtil::GetInstance().combKeysHashMap_.clear();
}
}

void SyncAndGetWhiteListFuzzTest(FuzzedDataProvider &fdp)
{
    TYPE_WHITE_LIST_VEC stableWhiteList = BuildStableWhiteListVec();
    WhiteListUtil::GetInstance().SyncWhiteList(STABLE_DEVICE_ID, stableWhiteList);

    TYPE_WHITE_LIST_VEC stableOutVec;
    WhiteListUtil::GetInstance().GetWhiteList(STABLE_DEVICE_ID, stableOutVec);

    std::string deviceId = PickDeviceId(fdp);
    TYPE_WHITE_LIST_VEC vecWhiteList = BuildWhiteListVec(fdp);
    WhiteListUtil::GetInstance().SyncWhiteList(deviceId, vecWhiteList);

    TYPE_WHITE_LIST_VEC outVec;
    WhiteListUtil::GetInstance().GetWhiteList(deviceId, outVec);
}

void IsNeedFilterOutFuzzTest(FuzzedDataProvider &fdp)
{
    WhiteListUtil::GetInstance().SyncWhiteList(STABLE_DEVICE_ID, BuildStableWhiteListVec());

    BusinessEvent matchedEvent;
    matchedEvent.pressedKeys = { FIRST_PRESSED_KEY };
    matchedEvent.keyCode = MATCHED_KEY_CODE;
    matchedEvent.keyAction = MATCHED_KEY_ACTION;
    WhiteListUtil::GetInstance().IsNeedFilterOut(STABLE_DEVICE_ID, matchedEvent);

    BusinessEvent unmatchedEvent;
    unmatchedEvent.pressedKeys = { UNMATCHED_PRESSED_KEY };
    unmatchedEvent.keyCode = UNMATCHED_KEY_CODE;
    unmatchedEvent.keyAction = UNMATCHED_KEY_ACTION;
    WhiteListUtil::GetInstance().IsNeedFilterOut(STABLE_DEVICE_ID, unmatchedEvent);
    WhiteListUtil::GetInstance().IsNeedFilterOut("unknown_device_for_fuzz", matchedEvent);

    std::string deviceId = PickDeviceId(fdp);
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
    std::string deviceId = PickDeviceId(fdp);
    WhiteListUtil::GetInstance().ClearWhiteList(deviceId);
    ResetWhiteListState();
}

void LineParseFuzzTest(FuzzedDataProvider &fdp)
{
    std::vector<std::string> stableLines = {
        "1|2,3,1",
        "1234",
        "",
        std::string(OVER_LENGTH_LINE_SIZE, '1'),
        "1,2,3,4,5,6",
        "1|2|3|4|5|6|7|8|9|10|11|12|13",
        "abc",
    };
    for (auto stableLine : stableLines) {
        WhiteListUtil::GetInstance().IsValidLine(stableLine);
        WhiteListUtil::GetInstance().CheckIsNumber(stableLine);
        TYPE_KEY_CODE_VEC vecKeyCode;
        TYPE_COMBINATION_KEY_VEC vecCombinationKey;
        WhiteListUtil::GetInstance().SplitCombinationKey(stableLine, vecKeyCode, vecCombinationKey);
        if (WhiteListUtil::GetInstance().CheckIsNumber(stableLine)) {
            vecKeyCode.push_back(std::stoi(stableLine));
        }
    }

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
    BusinessEvent stableEvent;
    stableEvent.pressedKeys = { FIRST_PRESSED_KEY, SECOND_PRESSED_KEY };
    stableEvent.keyCode = MATCHED_KEY_CODE;
    stableEvent.keyAction = MATCHED_KEY_ACTION;
    WhiteListUtil::GetInstance().GetBusinessEventHash(stableEvent);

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
    std::unordered_set<std::string> stableTargetSet;
    TYPE_COMBINATION_KEY_VEC stableCombKeys = {
        TYPE_KEY_CODE_VEC { FIRST_PRESSED_KEY, SECOND_PRESSED_KEY },
        TYPE_KEY_CODE_VEC { MATCHED_KEY_CODE },
        TYPE_KEY_CODE_VEC { MATCHED_KEY_ACTION },
    };
    WhiteListUtil::GetInstance().GetCombKeysHash(stableCombKeys, stableTargetSet);

    TYPE_COMBINATION_KEY_VEC invalidCombKeys = { TYPE_KEY_CODE_VEC { FIRST_PRESSED_KEY } };
    WhiteListUtil::GetInstance().GetCombKeysHash(invalidCombKeys, stableTargetSet);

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
    OHOS::DistributedHardware::DistributedInput::ResetWhiteListState();
    OHOS::DistributedHardware::DistributedInput::SyncAndGetWhiteListFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::IsNeedFilterOutFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::LineParseFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::BusinessEventHashFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::CombKeysHashFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::ClearWhiteListFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::ResetWhiteListState();
    return 0;
}
