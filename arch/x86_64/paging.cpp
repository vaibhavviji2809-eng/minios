#include <stdint.h>

namespace arch {
constexpr uint64_t PagePresent = 1ull << 0;
constexpr uint64_t PageWritable = 1ull << 1;

alignas(4096) static uint64_t pml4[512];

void init_paging() {
    pml4[0] = PagePresent | PageWritable;
}
}
