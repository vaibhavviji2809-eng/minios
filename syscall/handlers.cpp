namespace console {
void print(const char* text);
}

namespace syscall {
long write(const char* text) {
    console::print(text);
    return 0;
}

[[noreturn]] void exit(int) {
    while (true) {
        asm volatile("hlt");
    }
}
}
