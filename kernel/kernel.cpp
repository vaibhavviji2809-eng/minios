#include <stdint.h>

namespace console {
void clear();
void print(const char* text);
}

extern "C" int kernel_main() {
    console::clear();
    console::print("MiniOS booted!\n");
    console::print("Phase 2 kernel entry reached.\n");

    while (true) {
        asm volatile("hlt");
    }
}
