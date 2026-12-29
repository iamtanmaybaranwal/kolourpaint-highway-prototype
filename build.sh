set -e
O=${1:--O2}
F="-std=c++20 -fPIC $O -DNDEBUG $(pkg-config --cflags Qt6Gui)"
for f in BlitzOld BlitzNew BlitzPacked convolve_plain; do g++ $F -c $f.cpp -o $f.o; done
for f in convolve_hwy packed_hwy; do g++ $F -ffp-contract=off -I. -c $f.cpp -o $f.o; done
L="BlitzOld.o BlitzNew.o BlitzPacked.o convolve_plain.o convolve_hwy.o packed_hwy.o $(pkg-config --libs Qt6Gui) -lhwy"
g++ $F bench.cpp -o bench $L
g++ $F cmp.cpp -o small_images $L
