#include <stdint.h>

namespace arch {
static inline void outb(uint16_t port, uint8_t value) {
    asm volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

void init_timer() {
    constexpr uint32_t input_hz = 1193182;
    constexpr uint32_t target_hz = 100;
    constexpr uint16_t divisor = input_hz / target_hz;

    outb(0x43, 0x36);
    outb(0x40, divisor & 0xff);
    outb(0x40, (divisor >> 8) & 0xff);
}
}
