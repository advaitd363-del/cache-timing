cache-timing

I wrote these programs to learn how the cache, memory and CPU behave, by timing a memory read in CPU clock ticks and seeing how much longer it takes when the data is not in the cache. It is groundwork for understanding cache attacks like Flush+Reload, Spectre and Meltdown.

Everything here is x86-64 only (rdtsc, clflush and the fence instructions don't exist on ARM). I ran it on an Intel Core Ultra 9 288V under Arch Linux. This CPU has two kinds of cores: CPUs 0-3 are performance cores and CPUs 4-7 are efficiency cores, which turned out to matter (see below).

Files
t1.cpp, t2.cpp: the functions I use to time an operation, here reading a variable from memory. They also show that reading the clock itself takes time.
t3.cpp: compares a timed read with and without fences, and computes the median.
t4.cpp: the final one. Times reads at different offsets and prints the median of each.

What I measured
All numbers are in TSC ticks, not exact core clock cycles. The TSC runs at a constant rate while the core clock speeds up and slows down, so the numbers only mean something when compared with other numbers from this machine. If the TSC is about 3.3 GHz (I estimated that, I did not measure it), 336 ticks is around 100 ns.

Cost of reading the clock
Two rdtsc calls with nothing between them gave 82 86 74 90 110 86 94 116 (8 samples, median 88). So the clock read is not free and it is added to everything I time. That is why I measure an empty window as a baseline.

Fences
Variant	Samples	Median
nothing between the two rdtsc	82 86 74 90 110 86 94 116	88
one read, no fences	90 74 94 94 122 86 134 82	92
one read, with fences	172 164 172 176 172 164 164 168	170

Without fences the read looks free, because the CPU can move it outside the timing window. With fences the number goes up by about 80 ticks, which is the cost of the fences. volatile is also needed so the compiler doesn't remove the read, but it only stops the compiler, not the CPU.

Hit vs miss
1000 samples each, median:

Case	Ticks
empty window (baseline)	38
read from cache	42
read after _mm_clflush	336

Subtracting the baseline, a hit costs about 4 ticks and a miss about 298. A read that has to go to main memory is far slower than a cached one, and the two are far enough apart that a single read is enough to tell which one it was.

Cache line size
I flushed a buffer, loaded buf[0], then timed a read of buf[k] for every k from 0 to 255 (1000 trials each, median for every k).

k = 1 to 63: about 44 ticks. These are in the same line as buf[0], which is already loaded.
k = 64 and up: about 330 ticks. These are in other lines that I flushed.

The jump is at 64, so the line size is 64 bytes. k = 0 reads a bit higher (58 to 62), probably because it is the first measurement and the clock is still ramping up.

Which core it runs on
I ran the line-size program three times: pinned to CPU 0 (a P-core), pinned to CPU 5 (an E-core), and not pinned. Median of the per-offset medians:

Run	Hit	Miss	Gap
pinned, CPU 0 (P-core)	44	334	290
pinned, CPU 5 (E-core)	54	982	928
not pinned	44	344	300
The jump is at 64 in all three runs.
Not pinned looks almost the same as pinned to the P-core, so the scheduler was probably keeping the program on a P-core. Pinning made the data a little cleaner (fewer spikes) but not by much.
On the E-core a miss is about 3 times slower. The lower clock speed only explains about 1.3 times of that. I think the rest comes from a different path to memory on the E-cores, but I did not test that.
E-core misses are not one value. They come out around 996, 614 and 410, so I can't say why.

I only did one run of each, so the E-core numbers especially need repeating.

What the instructions do
_mm_mfence(): all loads and stores before it finish before any after it start. This keeps the timed read inside the timing window.
_mm_lfence(): same idea for instructions around rdtsc, so the clock is read at the right moment.
_mm_clflush(p): removes the cache line holding p from every cache level, so the next read has to go to main memory.
Things that went wrong
My first version flushed the wrong index and the read was commented out, so every result was a flat 48. A result that is suspiciously the same everywhere usually means the setup is wrong, not that the effect is small.
My quickselect for the median had < where it needed <=, which gave wrong answers on duplicate values. I found it by comparing against a sorted copy on random inputs.
A few offsets show spikes of 600-700. I think that is system noise. The median handles most of it, which is why I use medians and not averages.
Limitations

One machine, x86 only, one run of each core experiment, the ticks to nanoseconds conversion is a guess, and I haven't measured cache sizes, associativity or L2/L3 latency.
