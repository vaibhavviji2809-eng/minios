#include <stdint.h>

namespace benchmarks {
struct Results {
    uint64_t scheduler_latency_ticks;
    uint64_t allocation_ticks;
    uint64_t filesystem_ticks;
    uint64_t context_switch_ticks;
    uint64_t boot_ticks;
};

Results run_all() {
    return {0, 0, 0, 0, 0};
}
}
