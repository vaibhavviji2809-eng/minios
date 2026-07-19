#include <stdint.h>

namespace memory {
bool reserve_lazy_region(uint64_t start, uint64_t size, uint64_t flags) {
    (void)start;
    (void)size;
    (void)flags;
    return true;
}
}
