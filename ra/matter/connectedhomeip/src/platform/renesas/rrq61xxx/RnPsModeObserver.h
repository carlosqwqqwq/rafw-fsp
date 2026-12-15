/*
 *
 *    Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *    All rights reserved.
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the License is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the License for the specific language governing permissions and
 *    limitations under the License.
 */

/**
 *    @file
 *          Wi-Fi power-save ("sleep-4") driving, expressed as an ICD state
 *          observer.
 *
 *          The Matter ICD manager publishes idle/active transitions through
 *          chip::app::ICDStateObserver. This module hooks that published
 *          interface to enter and leave Wi-Fi power-save mode, so no Matter
 *          core or cluster source needs to know about PMGR.
 */

#pragma once

namespace chip {
namespace DeviceLayer {
namespace Renesas {

/**
 * Register the Wi-Fi power-save observer with the ICD manager.
 *
 * Must be called after chip::Server::Init(), which constructs the ICD manager.
 * Compiles to a no-op unless both USE_MATTER_PMGR_SLEEP4 and
 * CHIP_CONFIG_ENABLE_ICD_SERVER are enabled, so callers need no guard.
 */
void RegisterPsModeIcdStateObserver();

} // namespace Renesas
} // namespace DeviceLayer
} // namespace chip
