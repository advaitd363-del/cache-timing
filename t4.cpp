#include <x86intrin.h>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <algorithm>

alignas(256) static volatile uint8_t buf[512];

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

int main () {
    for (int k = 0; k < 256; k++) {
        std::vector<uint64_t> record;
        for (int i = 0; i < 1000; i++) {
            for (int j = 0; j < 256; j++) _mm_clflush((const void *)&buf[j]);
            _mm_mfence();
            time_read(&buf[0]);
            uint64_t t = time_read(&buf[k]);
            record.push_back(t);
        }
        std::printf("k: %d median: %llu\n" , k , (unsigned long long)median(record));
    }
}