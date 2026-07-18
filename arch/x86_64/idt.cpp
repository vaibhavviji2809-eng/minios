#include <stdint.h>

namespace arch {
struct IdtEntry {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t flags;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t zero;
} __attribute__((packed));

static IdtEntry entries[256];

void set_idt_gate(uint8_t vector, void (*handler)()) {
    uint64_t address = reinterpret_cast<uint64_t>(handler);
    entries[vector].offset_low = address & 0xffff;
    entries[vector].selector = 0x08;
    entries[vector].ist = 0;
    entries[vector].flags = 0x8e;
    entries[vector].offset_mid = (address >> 16) & 0xffff;
    entries[vector].offset_high = (address >> 32) & 0xffffffff;
    entries[vector].zero = 0;
}
}
