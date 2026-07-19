#include <stdint.h>

namespace smp {
bool compare_exchange(volatile uint32_t* target, uint32_t expected, uint32_t desired) {
    uint8_t result;
    asm volatile("lock cmpxchgl %3, %1; sete %0"
                 : "=q"(result), "+m"(*target), "+a"(expected)
                 : "r"(desired)
                 : "memory");
    return result != 0;
}
}
