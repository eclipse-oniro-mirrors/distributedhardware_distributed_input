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

#include "dinputsinkstate_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include <linux/input.h>

#include <fuzzer/FuzzedDataProvider.h>

#include "constants_dinput.h"
#include "dinput_sink_state.h"
#include "touchpad_event_fragment.h"
#include "touchpad_event_fragment_mgr.h"

namespace OHOS {
namespace DistributedHardware {
namespace DistributedInput {
namespace {
constexpr int32_t MAX_DH_IDS = 5;
constexpr int32_t MAX_EVENTS = 5;

RawEvent BuildRawEvent(FuzzedDataProvider &fdp)
{
    RawEvent event;
    event.when = fdp.ConsumeIntegral<int64_t>();
    event.type = fdp.ConsumeIntegral<uint32_t>();
    event.code = fdp.ConsumeIntegral<uint32_t>();
    event.value = fdp.ConsumeIntegral<int32_t>();
    event.descriptor = fdp.ConsumeRandomLengthString();
    event.path = fdp.ConsumeRandomLengthString();
    return event;
}

RawEvent BuildStableEvent(uint32_t type, uint32_t code, int32_t value)
{
    RawEvent event;
    event.when = 1;
    event.type = type;
    event.code = code;
    event.value = value;
    event.descriptor = "touchpad_dhid_for_fuzz";
    event.path = "/dev/input/event_fuzz";
    return event;
}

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

void RecordAndRemoveDhIdsFuzzTest(FuzzedDataProvider &fdp)
{
    DInputSinkState::GetInstance().Init();
    std::vector<std::string> dhIds = BuildDhIds(fdp);
    // Use THROUGH_IN to avoid triggering remote-session simulation that needs a live session.
    int32_t sessionId = fdp.ConsumeIntegral<int32_t>();
    DInputSinkState::GetInstance().RecordDhIds(dhIds, DhIdState::THROUGH_IN, sessionId);

    for (const auto &dhId : dhIds) {
        DInputSinkState::GetInstance().GetStateByDhid(dhId);
        DInputSinkState::GetInstance().IsDhIdDown(dhId);
    }
    DInputSinkState::GetInstance().RemoveDhIds(dhIds);
}

void KeyDownStateFuzzTest(FuzzedDataProvider &fdp)
{
    int32_t count = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_EVENTS);
    std::vector<RawEvent> events;
    for (int32_t i = 0; i < count; i++) {
        RawEvent event = BuildRawEvent(fdp);
        events.push_back(event);
        DInputSinkState::GetInstance().AddKeyDownState(event);
        DInputSinkState::GetInstance().CheckAndSetLongPressedKeyOrder(event);
    }
    for (const auto &event : events) {
        DInputSinkState::GetInstance().IsDhIdDown(event.descriptor);
        DInputSinkState::GetInstance().RemoveKeyDownState(event);
    }
}

void TouchPadResetFuzzTest(FuzzedDataProvider &fdp)
{
    int32_t count = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_EVENTS);
    std::vector<RawEvent> events;
    for (int32_t i = 0; i < count; i++) {
        events.push_back(BuildRawEvent(fdp));
    }
    DInputSinkState::GetInstance().SimulateTouchPadStateReset(events);

    std::string dhId = fdp.ConsumeRandomLengthString();
    RawEvent btnEvent = BuildRawEvent(fdp);
    DInputSinkState::GetInstance().SimulateMouseBtnMouseUpState(dhId, btnEvent);
}

void TouchPadFragmentFuzzTest(FuzzedDataProvider &fdp)
{
    RawEvent downEvent = BuildStableEvent(EV_KEY, BTN_TOUCH, KEY_DOWN_STATE);
    RawEvent moveEvent = BuildStableEvent(EV_KEY, BTN_TOOL_FINGER, KEY_DOWN_STATE);
    RawEvent upEvent = BuildStableEvent(EV_KEY, BTN_TOUCH, KEY_UP_STATE);
    RawEvent synEvent = BuildStableEvent(EV_SYN, SYN_REPORT, 0);
    RawEvent absXEvent = BuildStableEvent(EV_ABS, ABS_X, 10);
    RawEvent absMtYEvent = BuildStableEvent(EV_ABS, ABS_MT_POSITION_Y, 20);

    TouchPadEventFragment fragment;
    fragment.IsShouldDrop();
    fragment.IsTouchPadOptStart();
    fragment.IsTouchPadOptFinish();
    fragment.PushEvent(downEvent);
    fragment.PushEvent(synEvent);
    fragment.IsShouldDrop();
    fragment.IsTouchPadOptStart();
    fragment.IsTouchPadOptFinish();
    fragment.GetEvents();

    TouchPadEventFragment finishFragment;
    finishFragment.PushEvent(upEvent);
    finishFragment.PushEvent(synEvent);
    finishFragment.IsTouchPadOptFinish();
    finishFragment.GetEvents();

    TouchPadEventFragmentMgr fragmentMgr;
    fragmentMgr.IsPositionEvent(absXEvent);
    fragmentMgr.IsPositionEvent(absMtYEvent);
    fragmentMgr.IsSynEvent(synEvent);
    fragmentMgr.IsSynEvent(upEvent);

    std::string dhId = fdp.ConsumeRandomLengthString();
    if (dhId.empty()) {
        dhId = "touchpad_dhid_for_fuzz";
    }
    fragmentMgr.PushEvent(dhId, absXEvent);
    fragmentMgr.PushEvent(dhId, downEvent);
    fragmentMgr.PushEvent(dhId, moveEvent);
    fragmentMgr.PushEvent(dhId, synEvent);
    fragmentMgr.PushEvent(dhId, upEvent);
    fragmentMgr.PushEvent(dhId, synEvent);
    fragmentMgr.GetAndClearEvents(dhId);

    std::string incompleteDhId = dhId + "_incomplete";
    fragmentMgr.PushEvent(incompleteDhId, upEvent);
    fragmentMgr.PushEvent(incompleteDhId, synEvent);
    fragmentMgr.Clear(incompleteDhId);
}

void ClearStatesFuzzTest(FuzzedDataProvider &fdp)
{
    (void)fdp;
    DInputSinkState::GetInstance().GetTouchPadEventFragMgr();
    DInputSinkState::GetInstance().ClearDeviceStates();
    DInputSinkState::GetInstance().Release();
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
    OHOS::DistributedHardware::DistributedInput::RecordAndRemoveDhIdsFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::KeyDownStateFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::TouchPadResetFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::TouchPadFragmentFuzzTest(fdp);
    OHOS::DistributedHardware::DistributedInput::ClearStatesFuzzTest(fdp);
    return 0;
}
