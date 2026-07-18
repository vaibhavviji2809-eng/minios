namespace arch {
struct GdtPointer {
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));

void load_gdt() {
}
}
