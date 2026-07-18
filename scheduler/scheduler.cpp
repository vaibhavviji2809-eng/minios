#include <stdint.h>

namespace scheduler {
static uint64_t ticks = 0;

void tick() {
    ++ticks;
}

uint64_t uptime_ticks() {
    return ticks;
}

void yield() {
}
}
