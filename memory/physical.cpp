#include <stdint.h>

namespace memory {
constexpr uint64_t PageSize = 4096;
static uint64_t total_pages = 0;
static uint64_t used_pages = 0;

void init_physical() {
    total_pages = 0;
    used_pages = 0;
}

void mark_page_used(uint64_t) {
    ++used_pages;
}

uint64_t free_pages() {
    return total_pages > used_pages ? total_pages - used_pages : 0;
}
}
