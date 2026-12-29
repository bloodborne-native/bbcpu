/* SPDX-License-Identifier: MPL-2.0 */
/* bbcpu_thread_exit: threads that ran guest code and ended leave no CPU state behind (macOS;
 * tools/cpu/test_jit.sh runs it translated and interpreted). */
#include "../src/cpu/bbcpu.h"
#include <assert.h>
#include <malloc/malloc.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

uint64_t bb_image_base;

void *runtime_low_map(size_t size, int prot) {
    void *p = mmap(NULL, size, prot, MAP_PRIVATE | MAP_ANON, -1, 0);
    return p == MAP_FAILED ? NULL : p;
}

enum { THREADS = 300, STACK = 1 << 16 };
static uint8_t *guest;

static void *worker(void *stack) {
    const uint64_t argument = 41;
    assert(bbcpu_call_on_stack((uintptr_t)guest, 1, &argument, stack, STACK) == 42);
    assert(bbcpu_guest_rip() != 0);
    bbcpu_thread_exit();
    assert(bbcpu_guest_rip() == 0);
    bbcpu_thread_exit(); /* nothing left: no effect */
    return NULL;
}
static void run(int threads, void *stack) {
    for (int i = 0; i < threads; ++i) {
        pthread_t t;
        assert(pthread_create(&t, NULL, worker, stack) == 0);
        assert(pthread_join(t, NULL) == 0);
    }
}
static size_t used(void) {
    malloc_statistics_t s;
    malloc_zone_statistics(NULL, &s);
    return s.size_in_use;
}

int main(void) {
    guest = runtime_low_map(1 << 16, PROT_READ | PROT_WRITE);
    void *stack = runtime_low_map(STACK, PROT_READ | PROT_WRITE);
    assert(guest && stack);
    static const uint8_t code[] = {0x48, 0x8d, 0x47, 0x01, 0xc3}; /* lea rax, [rdi+1]; ret */
    memcpy(guest, code, sizeof(code));
    bbcpu_add_guest_code((uintptr_t)guest, 1 << 16);
    run(4, stack);
    const size_t before = used();
    run(THREADS, stack);
    const size_t after = used(), grown = after > before ? after - before : 0;
    printf("thread exit: %d threads, %zu KiB kept\n", THREADS, grown >> 10);
    assert(grown < 1 << 20); /* one thread's branch cache alone is 1 MiB */
    return 0;
}
