namespace console {
void print(const char* text);
}

extern "C" int printf(const char* text) {
    console::print(text);
    return 0;
}
