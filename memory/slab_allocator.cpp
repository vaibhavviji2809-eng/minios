#include <stddef.h>

namespace memory {
void* slab_alloc(size_t) {
    return nullptr;
}

void slab_free(void*) {
}
}
