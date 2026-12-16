#include <cstdint>
#include <iostream>
#include <random>
#include <cstdlib>

uint32_t isqrt_iterative(uint32_t);
uint32_t isqrt_unrolled(uint32_t);

int main() {
    unsigned count = 0;
    auto check = [&](uint32_t x) {
        const uint64_t r = isqrt_iterative(x);
        if (r != isqrt_unrolled(x) || r*r > x || (r+1)*(r+1) <= x) {
            std::cerr << "FAIL at " << x << '\n';
            std::exit(1);
        }
        ++count;
    };
    for (uint32_t n=0; n<65536; ++n) {
        const uint32_t x = n*n;
        check(x);
        if (x != 0) check(x-1);
        check(x+1);
    }
    check(UINT32_MAX);
    std::mt19937 rng(42);
    for (int i=0; i<100000; ++i) check(rng());
    std::cout << "PASS: " << count << " inputs\n";
}
