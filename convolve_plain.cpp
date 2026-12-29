// Same planar layout, no SIMD library: shows how much is layout vs Highway.
#include "convolve_hwy.h"
void convolveRowPlain(const ConvolveRow *rows, const float *kernel, int size, const uint32_t *alphaSrc, uint32_t *dest, size_t width) {
    for (size_t x = 0; x < width; ++x) {
        float v[3] = {0, 0, 0}; const float *m = kernel;
        for (int ky = 0; ky < size; ++ky)
            for (int kx = 0; kx < size; ++kx, ++m)
                for (int c = 0; c < 3; ++c) v[c] += *m * rows[ky].c[c][x + kx];
        uint32_t o = alphaSrc[x] & 0xFF000000u;
        for (int c = 0; c < 3; ++c) { float f = v[c]; f = f < 0 ? 0 : f > 255 ? 255 : f + 0.5f; o |= uint32_t((unsigned char)f) << (16 - 8 * c); }
        dest[x] = o;
    }
}
