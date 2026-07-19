#include <stdint.h>

namespace console {
void print(const char* text);
}

namespace scheduler {
void tick();
}

namespace memory {
bool handle_page_fault(uint64_t fault_address, unsigned error_code);
}

extern "C" void isr_divide_by_zero() {
    console::print("Exception: divide by zero\n");
}

extern "C" void isr_general_protection_fault() {
    console::print("Exception: general protection fault\n");
}

extern "C" void isr_page_fault_with_error(unsigned error_code) {
    unsigned long long fault_address = 0;
    asm volatile("mov %%cr2, %0" : "=r"(fault_address));
    if (!memory::handle_page_fault(fault_address, error_code)) {
        console::print("Exception: page fault\n");
    }
}

extern "C" void isr_page_fault() {
    isr_page_fault_with_error(0);
}

extern "C" void irq_timer() {
    scheduler::tick();
}

namespace arch {
void init_interrupts() {
    console::print("IDT initialized\n");
}
}
