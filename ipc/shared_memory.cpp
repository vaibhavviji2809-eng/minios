#include <stddef.h>

namespace memory {
void* kmalloc(size_t size);
}

namespace ipc {
struct SharedRegion {
    void* address;
    size_t size;
    unsigned ref_count;
};

SharedRegion create_shared_region(size_t size) {
    return {memory::kmalloc(size), size, 1};
}

void retain(SharedRegion& region) {
    ++region.ref_count;
}

void release(SharedRegion& region) {
    if (region.ref_count > 0) {
        --region.ref_count;
    }
}
}
