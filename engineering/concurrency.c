/* C17 source with Win32/POSIX thread adapters; no C++ dependency. */
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <pthread.h>
#endif
#include <stdio.h>
#include <stdlib.h>

enum { WORKERS = 4, ITERATIONS = 10000 };
typedef struct {
#if defined(_WIN32)
    CRITICAL_SECTION mutex;
#else
    pthread_mutex_t mutex;
#endif
    unsigned counter;
} shared_state;
typedef struct { shared_state *shared; unsigned completed; int error; } worker_state;

static int work(worker_state *w) {
    for (unsigned i = 0; i < ITERATIONS; ++i) {
#if defined(_WIN32)
        EnterCriticalSection(&w->shared->mutex);
        ++w->shared->counter;
        LeaveCriticalSection(&w->shared->mutex);
#else
        if (pthread_mutex_lock(&w->shared->mutex)) return 1;
        ++w->shared->counter;
        if (pthread_mutex_unlock(&w->shared->mutex)) return 1;
#endif
        ++w->completed;
    }
    return 0;
}
#if defined(_WIN32)
static DWORD WINAPI run_worker(LPVOID arg) {
    worker_state *w = arg;
    w->error = work(w);
    return 0;
}
#else
static void *run_worker(void *arg) {
    worker_state *w = arg;
    w->error = work(w);
    return NULL;
}
#endif
int main(void) {
    shared_state s = {0};
    worker_state workers[WORKERS] = {0};
    unsigned started = 0;
    int failed = 0;
#if defined(_WIN32)
    HANDLE threads[WORKERS];
    InitializeCriticalSection(&s.mutex);
#else
    pthread_t threads[WORKERS];
    if (pthread_mutex_init(&s.mutex, NULL)) return 1;
#endif
    for (unsigned i = 0; i < WORKERS; ++i) {
        workers[i].shared = &s;
#if defined(_WIN32)
        threads[i] = CreateThread(NULL, 0, run_worker, &workers[i], 0, NULL);
        if (!threads[i]) break;
#else
        if (pthread_create(&threads[i], NULL, run_worker, &workers[i])) break;
#endif
        ++started;
    }
    for (unsigned i = 0; i < started; ++i) {
#if defined(_WIN32)
        if (WaitForSingleObject(threads[i], INFINITE) != WAIT_OBJECT_0) exit(2);
        if (!CloseHandle(threads[i])) failed = 1;
#else
        if (pthread_join(threads[i], NULL)) exit(2);
#endif
        if (workers[i].error || workers[i].completed != ITERATIONS) failed = 1;
    }
#if defined(_WIN32)
    DeleteCriticalSection(&s.mutex);
#else
    if (pthread_mutex_destroy(&s.mutex)) failed = 1;
#endif
    if (failed || started != WORKERS || s.counter != WORKERS * ITERATIONS) return 1;
    printf("C concurrency: %u workers, %u synchronized increments\n", started, s.counter);
    return 0;
}
