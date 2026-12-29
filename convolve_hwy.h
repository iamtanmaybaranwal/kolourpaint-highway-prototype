// SPDX-License-Identifier: BSD-2-Clause
#pragma once
#include <cstddef>
#include <cstdint>
// One output row. rows[k][c] = planar float row of channel c (0=r,1=g,2=b) for
// kernel line k, padded by size/2 replicated pixels on both sides.
struct ConvolveRow { const float *c[3]; };
void convolveRowHwy(const ConvolveRow *rows, const float *kernel, int size,
                    const uint32_t *alphaSrc, uint32_t *dest, size_t width);
void convolveRowPlain(const ConvolveRow *rows, const float *kernel, int size,
                      const uint32_t *alphaSrc, uint32_t *dest, size_t width);
const char *convolveTargetName();
void convolveSetTargets(int64_t mask); // 0 = automatic
