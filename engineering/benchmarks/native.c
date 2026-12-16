#if !defined(_WIN32)
#define _POSIX_C_SOURCE 200809L
#endif
#include "cfamily.h"
#include <inttypes.h>
#include <stdio.h>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <time.h>
#endif
enum { SAMPLES = 5, ITERATIONS = 200000 };
static double now_seconds(void) {
#if defined(_WIN32)
    LARGE_INTEGER counter, frequency;
    if (!QueryPerformanceFrequency(&frequency) || !QueryPerformanceCounter(&counter)) return -1;
    return (double)counter.QuadPart / (double)frequency.QuadPart;
#else
    struct timespec t;
    if (clock_gettime(CLOCK_MONOTONIC, &t)) return -1;
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
#endif
}
static int sample(int64_t *sum) {
    *sum = 0;
    for (int32_t i = 0; i < ITERATIONS; ++i) {
        int32_t result;
        if (!cf_add_i32(i, 7, &result)) return 0;
        *sum += result;
    }
    return 1;
}
int main(void) {
    const int64_t expected = (int64_t)ITERATIONS * (ITERATIONS - 1) / 2 + 7LL * ITERATIONS;
    int64_t sum;
    if (!sample(&sum) || sum != expected) return 1; /* warmup, not timed */
#if defined(__clang__)
    printf("compiler=Clang %s\n", __clang_version__);
#elif defined(_MSC_VER)
    printf("compiler=MSVC %d\n", _MSC_VER);
#elif defined(__GNUC__)
    printf("compiler=GCC %s\n", __VERSION__);
#else
    puts("compiler=unknown");
#endif
#if defined(_WIN32)
    puts("os=Windows clock=QPC");
#elif defined(__APPLE__)
    puts("os=macOS clock=CLOCK_MONOTONIC");
#else
    puts("os=POSIX clock=CLOCK_MONOTONIC");
#endif
    printf("benchmark=checked_add samples=%d iterations_per_sample=%d warmup=1\n", SAMPLES, ITERATIONS);
    double times[SAMPLES];
    for (int i = 0; i < SAMPLES; ++i) {
        double begin = now_seconds();
        if (begin < 0 || !sample(&sum) || sum != expected) return 2;
        double end = now_seconds();
        if (end <= begin) return 3;
        times[i] = (end - begin) * 1e9 / ITERATIONS;
        printf("sample=%d ns_per_op=%.3f checksum=%" PRId64 "\n", i+1, times[i], sum);
    }
    for (int i=1;i<SAMPLES;++i) {
        double v=times[i]; int j=i;
        while(j>0 && times[j-1]>v) { times[j]=times[j-1]; --j; }
        times[j]=v;
    }
    printf("median_ns_per_op=%.3f min=%.3f max=%.3f\n", times[SAMPLES/2], times[0], times[SAMPLES-1]);
    return 0;
}
