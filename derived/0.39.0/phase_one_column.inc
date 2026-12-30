/*
 * Phase One bad-column repair, two methods (HLSL and Metal Shading Language).
 *
 * Adapted from LibRaw 0.23 development sources (a8f6488f), src/decoders/load_mfbacks.cpp: LibRaw::phase_one_fix_col_pixel_avg, LibRaw::phase_one_fix_pixel_grad.
 *   Copyright 2019-2026 LibRaw LLC (info@libraw.org)
 * LibRaw in turn selected and arranged code from the Adobe DNG SDK, dng_bad_pixels.cpp: FixClusteredRect, FixSingleColumn.
 *   Copyright 2008-2019 Adobe Systems Incorporated
 *   All Rights Reserved.
 *   NOTICE: Adobe permits you to use, modify, and distribute this file in accordance with the terms of the Adobe license agreement
 *   accompanying it.
 *
 * LibRaw is dual licensed (LGPL 2.1 / CDDL 1.0); this file is used and distributed under the
 * COMMON DEVELOPMENT AND DISTRIBUTION LICENSE (CDDL) Version 1.0. See LICENSE.CDDL.
 * SPDX-License-Identifier: CDDL-1.0
 *
 * Modified by LapseOne, 2026: translated to a shader; returns the repaired value instead of storing it; samples
 * are read through a macro.
 *
 * The includer provides phase_one_offsets.inc, PHASE_ONE_FN (function prefix) and PHASE_ONE_RAW(p, count): the sample at the
 * (row, column) p, or 0 when p lies outside the image; count is incremented only for samples inside.
 */

/* averages: the first set that has a sample inside the image decides; -1 when none has */
PHASE_ONE_FN int phase_one_column_average(int2 p) {
    uint total = 0u, count = 0u;
    for (uint set = 0u; set < 3u && count == 0u; ++set)
        for (uint i = phase_one_average_sets[set]; i < phase_one_average_sets[set + 1u]; ++i)
            total += PHASE_ONE_RAW(p + phase_one_average_offsets[i], count);
    return count ? (int)((total + (count >> 1u)) / count) : -1;
}

/* gradient prediction: average along the directions whose gradient is within 3/2 of the smallest one */
PHASE_ONE_FN int phase_one_column_gradient(int2 p) {
    uint total = 0u, count = 0u, inside = 0u, i;
    const uint a = PHASE_ONE_RAW(p + int2(0, -2), inside), b = PHASE_ONE_RAW(p + int2(0, 2), inside);
    uint est[7], grad[7], min_grad = 0xFFFFFFFFu;
    for (i = 0u; i < 7u; ++i) {
        est[i] = 0u;
        grad[i] = 0u;
        for (uint j = 0u; j < 12u; j += 2u) {
            const uint x = PHASE_ONE_RAW(p + phase_one_gradient_offsets[i * 12u + j], inside);
            const uint y = PHASE_ONE_RAW(p + phase_one_gradient_offsets[i * 12u + j + 1u], inside);
            if (j == 0u) est[i] = x + y;
            grad[i] += max(x, y) - min(x, y);
        }
        min_grad = min(min_grad, grad[i]);
    }
    const uint limit = (min_grad * 3u) >> 1u;
    for (i = 0u; i < 7u; ++i)
        if (grad[i] <= limit) {
            total += est[i];
            count += 2u;
        }
    return (int)clamp((total + (count >> 1u)) / count, min(a, b), max(a, b));
}
