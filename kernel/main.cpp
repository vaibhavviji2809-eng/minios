namespace kernel {
void init();
}

namespace shell {
void start();
}

extern "C" void kernel_late_main() {
    kernel::init();
    shell::start();
}
