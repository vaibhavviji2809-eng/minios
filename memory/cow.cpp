#include <stdint.h>

namespace memory {
bool mark_copy_on_write(uint64_t virtual_address);
}

namespace scheduler::memory_api {
bool mark_copy_on_write(uint64_t virtual_address) {
    return memory::mark_copy_on_write(virtual_address);
}
}
