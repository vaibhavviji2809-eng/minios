#include <stdint.h>

namespace smp {
constexpr unsigned MaxCpus = 4;

struct CpuLocal {
    unsigned cpu_id;
    uint64_t scheduler_ticks;
};

static CpuLocal cpus[MaxCpus];

CpuLocal& current_cpu() {
    return cpus[0];
}
}
