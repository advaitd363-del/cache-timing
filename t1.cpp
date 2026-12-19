#include <x86intrin.h>
#include <cstdint>
#include <cstdio>

int main() {
    /*
    uint64_t t0 = __rdtsc();
    uint64_t t1 = __rdtsc();
    std::printf("t0=%llu  t1=%llu  diff=%llu\n",
        (unsigned long long)t0,
        (unsigned long long)t1,
        (unsigned long long)(t1 - t0));
    */
    uint64_t t0 = __rdtsc();
    volatile int s = 0;
    for (int i = 0; i < 10000; i++) s += i;
    uint64_t t1 = __rdtsc();
    std::printf("t0=%llu  t1=%llu  diff=%llu\n",
        (unsigned long long)t0,
        (unsigned long long)t1,
        (unsigned long long)(t1 - t0));
}