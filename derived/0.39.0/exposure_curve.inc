/*
 * Exposure curve for linear images, with highlight compression (C++).
 *
 * Adapted from LibRaw 0.23 development sources (a8f6488f), src/postprocessing/postprocessing_utils.cpp: LibRaw::exp_bef.
 *   Copyright 2019-2026 LibRaw LLC (info@libraw.org)
 *
 * LibRaw is dual licensed (LGPL 2.1 / CDDL 1.0); this file is used and distributed under the
 * COMMON DEVELOPMENT AND DISTRIBUTION LICENSE (CDDL) Version 1.0. See LICENSE.CDDL.
 * SPDX-License-Identifier: CDDL-1.0
 *
 * Modified by LapseOne, 2026: only fills the table, which the caller provides, and leaves applying it to the caller;
 * shift is not limited to [0.25, 8] here.
 */

#include <cmath>
#include <cstdint>

inline void linear_exposure_curve(float shift, float smooth, uint16_t* lut) {
    constexpr int last = 65535;
    if (smooth < 0.0f) smooth = 0.0f;
    if (smooth > 1.0f) smooth = 1.0f;
    if (shift <= 1.0f) {
        for (int i = 0; i <= last; ++i) lut[i] = static_cast<uint16_t>(static_cast<float>(i) * shift);
        return;
    }
    const float cstops = std::log(shift) / std::log(2.0f);
    const float room = cstops * 2.0f;
    const float roomlin = std::pow(2.0f, room);
    const float x2 = static_cast<float>(last);
    const float x1 = (x2 + 1.0f) / roomlin - 1.0f;
    const float y1 = x1 * shift;
    const float y2 = x2 * (1.0f + (1.0f - smooth) * (shift - 1.0f));
    const float sq3x = std::pow(x1 * x1 * x2, 1.0f / 3.0f);
    const float b = (y2 - y1 + shift * (3.0f * x1 - 3.0f * sq3x)) / (x2 + 2.0f * x1 - 3.0f * sq3x);
    const float a = (shift - b) * 3.0f * std::pow(x1 * x1, 1.0f / 3.0f);
    const float cc = y2 - a * std::pow(x2, 1.0f / 3.0f) - b * x2;
    for (int i = 0; i <= last; ++i) {
        const float x = static_cast<float>(i);
        const float y = a * std::pow(x, 1.0f / 3.0f) + b * x + cc;
        if (i < x1)
            lut[i] = static_cast<uint16_t>(static_cast<float>(i) * shift);
        else
            lut[i] = y < 0.0f ? 0 : y > static_cast<float>(last) ? static_cast<uint16_t>(last) : static_cast<uint16_t>(y);
    }
}
