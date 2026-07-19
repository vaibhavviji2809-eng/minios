#include <stdint.h>

namespace benchmarks {
struct Results {
    uint64_t scheduler_latency_ticks;
    uint64_t allocation_ticks;
    uint64_t filesystem_ticks;
    uint64_t context_switch_ticks;
    uint64_t boot_ticks;
};

using Probe = uint64_t (*)();

static uint64_t measure_delta(Probe before, Probe after) {
    uint64_t start = before != nullptr ? before() : 0;
    uint64_t end = after != nullptr ? after() : start;
    return end >= start ? end - start : 0;
}

uint64_t measure_boot_time(Probe uptime) {
    return uptime != nullptr ? uptime() : 0;
}

uint64_t measure_context_switch_latency(Probe before, Probe after) {
    return measure_delta(before, after);
}

uint64_t measure_allocation_throughput(Probe before, Probe after) {
    return measure_delta(before, after);
}

uint64_t measure_filesystem_throughput(Probe before, Probe after) {
    return measure_delta(before, after);
}

uint64_t measure_scheduler_latency(Probe before, Probe after) {
    return measure_delta(before, after);
}

Results run_all() {
    return {
        measure_scheduler_latency(nullptr, nullptr),
        measure_allocation_throughput(nullptr, nullptr),
        measure_filesystem_throughput(nullptr, nullptr),
        measure_context_switch_latency(nullptr, nullptr),
        measure_boot_time(nullptr),
    };
}
}
