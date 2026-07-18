namespace arch {
void init_cpu();
void init_interrupts();
void init_timer();
}

namespace memory {
void init_physical();
void init_virtual();
void init_heap();
}

namespace kernel {
void init() {
    arch::init_cpu();
    arch::init_interrupts();
    arch::init_timer();
    memory::init_physical();
    memory::init_virtual();
    memory::init_heap();
}
}
