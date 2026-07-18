namespace console {
void print(const char* text);
}

namespace shell {
void start() {
    console::print("MiniOS shell ready. Type help.\n> ");
}
}
