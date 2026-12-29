// SPDX-License-Identifier: BSD-2-Clause
#undef HWY_TARGET_INCLUDE
#define HWY_TARGET_INCLUDE "convolve_hwy.cpp"
#include <hwy/foreach_target.h>
#include <hwy/highway.h>
#include "convolve_hwy.h"
HWY_BEFORE_NAMESPACE();
namespace kpblitz { namespace HWY_NAMESPACE {
namespace hn = hwy::HWY_NAMESPACE;

// Vectorised over output pixels, taps visited in the same order as the scalar
// code, so every lane performs the same sequence of float operations.
template <class D, class V = hn::Vec<D>>
HWY_INLINE V Finish(D d, V v) {
    const V hi = hn::Set(d, 255.0f);
    v = hn::Min(hn::Max(v, hn::Zero(d)), hi);
    return hn::Add(v, hn::Set(d, 0.5f));
}

void Row(const ConvolveRow *HWY_RESTRICT rows, const float *HWY_RESTRICT kernel, int size,
         const uint32_t *HWY_RESTRICT alphaSrc, uint32_t *HWY_RESTRICT dest, size_t width) {
    const hn::ScalableTag<float> d;
    const hn::RebindToUnsigned<decltype(d)> du;
    const hn::RebindToSigned<decltype(d)> di;
    const size_t N = hn::Lanes(d);
    const auto alphaMask = hn::Set(du, 0xFF000000u);

    auto block = [&](size_t x, size_t n) HWY_ATTR {
        auto r = hn::Zero(d), g = hn::Zero(d), b = hn::Zero(d);
        const float *m = kernel;
        for (int ky = 0; ky < size; ++ky) {
            const float *pr = rows[ky].c[0] + x, *pg = rows[ky].c[1] + x, *pb = rows[ky].c[2] + x;
            for (int kx = 0; kx < size; ++kx, ++m) {
                const auto w = hn::Set(d, *m);
                r = hn::Add(r, hn::Mul(w, hn::LoadU(d, pr + kx)));
                g = hn::Add(g, hn::Mul(w, hn::LoadU(d, pg + kx)));
                b = hn::Add(b, hn::Mul(w, hn::LoadU(d, pb + kx)));
            }
        }
        const auto ri = hn::BitCast(du, hn::ConvertTo(di, Finish(d, r)));
        const auto gi = hn::BitCast(du, hn::ConvertTo(di, Finish(d, g)));
        const auto bi = hn::BitCast(du, hn::ConvertTo(di, Finish(d, b)));
        const auto a = hn::And(hn::LoadN(du, alphaSrc + x, n), alphaMask);
        const auto out = hn::Or(hn::Or(a, hn::ShiftLeft<16>(ri)), hn::Or(hn::ShiftLeft<8>(gi), bi));
        hn::StoreN(out, du, dest + x, n);
    };
    size_t x = 0;
    for (; x + N <= width; x += N) block(x, N);
    // Remainder: planar rows have slack at the end, only the store is partial.
    if (x < width) block(x, width - x);
}
const char *Name() { return hwy::TargetName(HWY_TARGET); }
}} // namespaces
HWY_AFTER_NAMESPACE();

#if HWY_ONCE
namespace kpblitz { HWY_EXPORT(Row); HWY_EXPORT(Name); }
void convolveRowHwy(const ConvolveRow *r, const float *k, int s, const uint32_t *a, uint32_t *d, size_t w)
{ using namespace kpblitz; HWY_DYNAMIC_DISPATCH(Row)(r, k, s, a, d, w); }
const char *convolveTargetName() { using namespace kpblitz; return HWY_DYNAMIC_DISPATCH(Name)(); }
void convolveSetTargets(int64_t m) { hwy::SetSupportedTargetsForTest(m); hwy::GetChosenTarget().Update(hwy::SupportedTargets()); }
#endif
