#include <cstdint>

// Restoring integer square root: floor(sqrt(x)), 16 radix-2 root digits.
static void step(uint32_t x, unsigned shift, uint32_t& root, uint32_t& rem) {
    rem = (rem << 2) | ((x >> shift) & 3u);
    root <<= 1;
    const uint32_t trial = (root << 1) | 1u;
    if (rem >= trial) { rem -= trial; root |= 1u; }
}

uint32_t isqrt_iterative(uint32_t x) {
    uint32_t root = 0, rem = 0;
    for (int i = 15; i >= 0; --i) {
        step(x, 2u * static_cast<unsigned>(i), root, rem);
    }
    return root;
}

uint32_t isqrt_unrolled(uint32_t x) {
    uint32_t root = 0, rem = 0;
    for (int i = 15; i >= 0; --i) {
#pragma HLS UNROLL
        step(x, 2u * static_cast<unsigned>(i), root, rem);
    }
    return root;
}
