#include <x86intrin.h>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <algorithm>

alignas(64) static volatile uint8_t x = 1;

static uint64_t quickselect(std::vector<uint64_t>& v , uint64_t idx) {
    uint64_t pivot = v[v.size() / 2];
    std::vector<uint64_t> lesser , greater;
    int equal = 0;
    for (int i = 0; i < (int)v.size(); i++) {
        if (v[i] > pivot) greater.push_back(v[i]);
        else if (v[i] < pivot) lesser.push_back(v[i]);
        else equal++;
    }
    if (lesser.size() > idx) return quickselect(lesser , idx);
    else if (lesser.size() + equal <= idx) return quickselect(greater , idx - lesser.size() - equal);
    else return pivot;
}
static uint64_t median(std::vector<uint64_t>& v) {
    if (v.size() % 2) return quickselect(v , v.size() / 2);
    return (quickselect(v , v.size() / 2) + quickselect(v , v.size() / 2 - 1)) / 2;
}
static inline uint64_t time_empty() {
    _mm_mfence();
    uint64_t t0 = __rdtsc();
    _mm_lfence();
    _mm_lfence();
    uint64_t t1 = __rdtsc();
    return t1 - t0;
}
static inline uint64_t time_read(volatile uint8_t* p) {
    _mm_mfence();
    uint64_t t0 = __rdtsc();
    _mm_lfence();
    uint8_t v = *p;
    _mm_lfence();
    uint64_t t1 = __rdtsc();
    (void)v;
    return t1 - t0;
}

int main() {
    const int N = 1000;
    std::vector<uint64_t> empty, cached, uncached;
    for (int i = 0; i < N; i++) empty.push_back(time_empty());
    for (int i = 0; i < N; i++) cached.push_back(time_read(&x));
    for (int i = 0; i < N; i++) {_mm_clflush((const void*)&x); _mm_mfence();uncached.push_back(time_read(&x));}
    std::printf("empty (fenced): %llu\n", (unsigned long long)median(empty));
    std::printf("cached read: %llu\n", (unsigned long long)median(cached));
    std::printf("uncached read: %llu\n" , (unsigned long long)median(uncached));
}