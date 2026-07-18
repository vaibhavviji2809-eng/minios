#include <stddef.h>
#include <stdint.h>

namespace memory {
static uint8_t heap_area[1024 * 1024];
static size_t heap_offset = 0;

void init_heap() {
    heap_offset = 0;
}

void* kmalloc(size_t size) {
    size = (size + 15) & ~static_cast<size_t>(15);
    if (heap_offset + size > sizeof(heap_area)) {
        return nullptr;
    }

    void* ptr = &heap_area[heap_offset];
    heap_offset += size;
    return ptr;
}

void kfree(void*) {
}
}
