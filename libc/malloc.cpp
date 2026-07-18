#include <stddef.h>

namespace memory {
void* kmalloc(size_t size);
void kfree(void* ptr);
}

extern "C" void* malloc(size_t size) {
    return memory::kmalloc(size);
}

extern "C" void free(void* ptr) {
    memory::kfree(ptr);
}
