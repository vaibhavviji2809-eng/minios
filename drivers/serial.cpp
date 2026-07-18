#include <stdint.h>

namespace drivers {
static inline void outb(uint16_t port, uint8_t value) {
    asm volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

void serial_write(char c) {
    outb(0x3f8, static_cast<uint8_t>(c));
}
}
