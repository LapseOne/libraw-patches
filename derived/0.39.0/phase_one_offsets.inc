/*
 * Phase One bad-column repair, offset tables (HLSL and Metal Shading Language).
 *
 * Adapted from LibRaw 0.23 development sources (a8f6488f), src/decoders/load_mfbacks.cpp: the tables of LibRaw::phase_one_fix_col_pixel_avg and LibRaw::phase_one_fix_pixel_grad.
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
 * Modified by LapseOne, 2026: flattened into int2 arrays, unused entries dropped.
 *
 * The includer defines PHASE_ONE_TABLE (the storage class of a constant table).
 */

/* (row, column) offsets of the averages method: three sets, tried in this order */
PHASE_ONE_TABLE int2 phase_one_average_offsets[16] = {
    int2(-2, -2), int2(-2, 2), int2(2, -2), int2(2, 2),
    int2(-2, -4), int2(-4, -2), int2(2, -4), int2(4, -2), int2(-2, 4), int2(-4, 2), int2(2, 4), int2(4, 2),
    int2(-4, -4), int2(-4, 4), int2(4, -4), int2(4, 4)};
/* first entry of each set, then the total */
PHASE_ONE_TABLE uint phase_one_average_sets[4] = {0u, 4u, 12u, 16u};

/* (row, column) offsets of the gradient method: seven directions, six pairs each */
PHASE_ONE_TABLE int2 phase_one_gradient_offsets[84] = {
    int2(-4, -2), int2(4, 2), int2(-3, -1), int2(1, 1), int2(-1, -1), int2(3, 1),
    int2(-4, -1), int2(0, 1), int2(-2, -1), int2(2, 1), int2(0, -1), int2(4, 1),
    int2(-2, -2), int2(2, 2), int2(-3, -1), int2(-1, 1), int2(-1, -1), int2(1, 1),
    int2(1, -1), int2(3, 1), int2(-2, -1), int2(0, 1), int2(0, -1), int2(2, 1),
    int2(-2, -4), int2(2, 4), int2(-1, -3), int2(1, 1), int2(-1, -1), int2(1, 3),
    int2(-2, -1), int2(0, 3), int2(-1, -2), int2(1, 2), int2(0, -3), int2(2, 1),
    int2(0, -2), int2(0, 2), int2(-1, -1), int2(-1, 1), int2(1, -1), int2(1, 1),
    int2(-1, -2), int2(-1, 2), int2(0, -1), int2(0, -1), int2(1, -2), int2(1, 2),
    int2(-2, 4), int2(2, -4), int2(-1, 3), int2(1, -1), int2(-1, 1), int2(1, -3),
    int2(-2, 1), int2(0, -3), int2(-1, 2), int2(1, -2), int2(0, 3), int2(2, -1),
    int2(-2, 2), int2(2, -2), int2(-3, 1), int2(-1, -1), int2(-1, 1), int2(1, -1),
    int2(1, 1), int2(3, -1), int2(-2, 1), int2(0, -1), int2(0, 1), int2(2, -1),
    int2(-4, 2), int2(4, -2), int2(-3, 1), int2(1, -1), int2(-1, 1), int2(3, -1),
    int2(-4, 1), int2(0, -1), int2(-2, 1), int2(2, -1), int2(0, 1), int2(4, -1)};
