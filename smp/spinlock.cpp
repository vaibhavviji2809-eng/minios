#include <stdint.h>

namespace smp {
bool compare_exchange(volatile uint32_t* target, uint32_t expected, uint32_t desired);

struct Spinlock {
    volatile uint32_t locked;
};

void lock(Spinlock& spinlock) {
    while (!compare_exchange(&spinlock.locked, 0, 1)) {
        asm volatile("pause");
    }
}

void unlock(Spinlock& spinlock) {
    spinlock.locked = 0;
}
}
