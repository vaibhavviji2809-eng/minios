namespace console {
void print(const char* text);
}

namespace kernel {
[[noreturn]] void panic(const char* message) {
    console::print("\nKERNEL PANIC: ");
    console::print(message);
    console::print("\n");

    while (true) {
        asm volatile("cli; hlt");
    }
}
}
