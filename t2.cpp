#include <x86intrin.h>
#include <cstdint>
#include <cstdio>

alignas(64) static volatile uint8_t x = 1;

int main() {
    std::printf("A) back-to-back rdtsc (nothing between):\n");
    for (int i = 0; i < 8; i++) {
        uint64_t t0 = __rdtsc();
        uint64_t t1 = __rdtsc();
        std::printf("%llu ", (unsigned long long)(t1 - t0));
    }
    std::printf("\nB) time one read of x, no fences:\n");
    for (int i = 0; i < 8; i++) {
        uint64_t t0 = __rdtsc();
        uint8_t v = x;
        uint64_t t1 = __rdtsc();
        (void)v;
        std::printf("%llu ", (unsigned long long)(t1 - t0));
    }
    std::printf("\nC) time one read of x, with fences:\n");
    for (int i = 0; i < 8; i++) {
        _mm_mfence();
        uint64_t t0 = __rdtsc();
        _mm_lfence();
        uint8_t v = x;
        _mm_lfence();
        uint64_t t1 = __rdtsc();
        (void)v;
        std::printf("%llu ", (unsigned long long)(t1 - t0));
    }
    std::printf("\n");
}