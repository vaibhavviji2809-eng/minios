namespace console {
void print(const char* text);
}

namespace scheduler {
void tick();
}

extern "C" void isr_divide_by_zero() {
    console::print("Exception: divide by zero\n");
}

extern "C" void isr_general_protection_fault() {
    console::print("Exception: general protection fault\n");
}

extern "C" void isr_page_fault() {
    console::print("Exception: page fault\n");
}

extern "C" void irq_timer() {
    scheduler::tick();
}

namespace arch {
void init_interrupts() {
    console::print("IDT initialized\n");
}
}
