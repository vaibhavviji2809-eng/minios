namespace fs {
struct File {
    const char* name;
};

struct Mount {
    const char* source;
    const char* target;
    const char* type;
};

int mount(const char*) {
    return 0;
}

int mount(const char* source, const char* target, const char* type) {
    (void)source;
    (void)target;
    (void)type;
    return 0;
}
}
