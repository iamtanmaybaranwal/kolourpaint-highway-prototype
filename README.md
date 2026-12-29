# KolourPaint convolve() with Google Highway: two prototypes

Both speed up Sharpen and Emboss, which share `convolve()` in `imagelib/effects/blitz.cpp`.
Both give the same output as the current code. Based on KolourPaint commit 42e8d17.

Written with Claude (AI). Read and understand every line before you use any of it,
and disclose the AI help in your merge request.

## The two options

| | Option A: packed | Option B: separate rows |
| --- | --- | --- |
| Idea | Read normal pixels, split colours inside CPU registers | Copy rows into separate R, G, B arrays first |
| Extra memory, Emboss on 4K | None | About 0.4 MB |
| Change to `convolve()` | Adds one call, keeps the edge code | Replaces the loop and the edge code |
| Better on | Light effects with AVX2 or newer | Heavy effects, and CPUs without AVX2 |
| Files | `packed_hwy.cpp`, `BlitzPacked.*` | `convolve_hwy.*`, `BlitzNew.*` |

## Other files

| File | What it is |
| --- | --- |
| `BlitzOld.*` | Current KolourPaint code, renamed for comparison |
| `bench.cpp` | Checks both options for exact output, then times them |
| `cmp.cpp` | Compares both options on very small images |
| `convolve_plain.cpp` | Option B without SIMD; needed to link |
| `overflow_repro.cpp` | Shows the out-of-bounds access in the current code |
| `0001-convolve-small-image-overflow.patch` | Small fix for that bug, no SIMD |

`BlitzPacked.cpp` already includes the bug fix. Option B avoids the bug by design.

## Run it (Ubuntu 24.04)

    sudo apt install g++ pkg-config qt6-base-dev libhwy-dev
    bash build.sh -O2 && ./bench        # full run
    ./bench quick                       # exactness check only
    ./small_images                         # very small images

## Reproduce the bug

    git clone https://invent.kde.org/graphics/kolourpaint.git
    g++ -std=c++20 -g -fPIC -fsanitize=address -Ikolourpaint/imagelib/effects \
        $(pkg-config --cflags Qt6Gui) overflow_repro.cpp \
        kolourpaint/imagelib/effects/blitz.cpp -o repro $(pkg-config --libs Qt6Gui)
    ./repro 4 20 e     # emboss, 4 px wide:  heap-buffer-overflow
    ./repro 5 20 s     # sharpen, 5 px wide: heap-buffer-overflow

Then `git apply` the patch inside `kolourpaint` and run it again: both print `ok`.

## Not tested yet

- ARM, RISC-V, macOS and Windows. On ARM, compilers may fuse multiply-add in the old
  scalar code, so the last bit can differ there.
- The full KolourPaint application. Only the effect functions were built and timed.
