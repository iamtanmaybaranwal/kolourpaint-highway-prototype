// SPDX-License-Identifier: BSD-2-Clause
// Packed variant: reads ARGB pixels straight from the image, no planar buffers.
#undef HWY_TARGET_INCLUDE
#define HWY_TARGET_INCLUDE "packed_hwy.cpp"
#include <hwy/foreach_target.h>
#include <hwy/highway.h>
#include <cstddef>
#include <cstdint>
HWY_BEFORE_NAMESPACE();
namespace kppacked { namespace HWY_NAMESPACE {
namespace hn = hwy::HWY_NAMESPACE;
// Handles whole vectors only and returns how many pixels were done.
size_t Middle(uint32_t *const *rows, size_t x0, const float *kernel, int size, const uint32_t *src, uint32_t *dest, size_t count) {
    const hn::ScalableTag<float> d; const hn::RebindToUnsigned<decltype(d)> du; const hn::RebindToSigned<decltype(d)> di;
    const size_t N = hn::Lanes(d); const auto ff = hn::Set(du, 0xFFu); const auto am = hn::Set(du, 0xFF000000u);
    auto fl = [&](auto v) HWY_ATTR { return hn::ConvertTo(d, hn::BitCast(di, v)); };
    auto fin = [&](auto v) HWY_ATTR { return hn::BitCast(du, hn::ConvertTo(di, hn::Add(hn::Min(hn::Max(v, hn::Zero(d)), hn::Set(d, 255.0f)), hn::Set(d, 0.5f)))); };
    size_t i = 0;
    for (; i + N <= count; i += N) {
        auto r = hn::Zero(d), g = hn::Zero(d), b = hn::Zero(d); const float *m = kernel;
        for (int ky = 0; ky < size; ++ky) { const uint32_t *s = rows[ky] + x0 + i;
            for (int kx = 0; kx < size; ++kx, ++m) {
                const auto w = hn::Set(d, *m); const auto p = hn::LoadU(du, s + kx);
                r = hn::Add(r, hn::Mul(w, fl(hn::And(hn::ShiftRight<16>(p), ff))));
                g = hn::Add(g, hn::Mul(w, fl(hn::And(hn::ShiftRight<8>(p), ff))));
                b = hn::Add(b, hn::Mul(w, fl(hn::And(p, ff)))); } }
        const auto a = hn::And(hn::LoadU(du, src + i), am);
        hn::StoreU(hn::Or(hn::Or(a, hn::ShiftLeft<16>(fin(r))), hn::Or(hn::ShiftLeft<8>(fin(g)), fin(b))), du, dest + i);
    }
    return i;
}
}}
HWY_AFTER_NAMESPACE();
#if HWY_ONCE
namespace kppacked { HWY_EXPORT(Middle); }
size_t convolvePacked(uint32_t *const *r, size_t x0, const float *k, int s, const uint32_t *src, uint32_t *d, size_t n) { using namespace kppacked; return HWY_DYNAMIC_DISPATCH(Middle)(r, x0, k, s, src, d, n); }
#endif
