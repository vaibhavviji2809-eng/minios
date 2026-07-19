#include <stdint.h>

namespace scheduler {
enum class Queue {
    High,
    Normal,
    Low,
};

struct Schedulable {
    unsigned id;
    unsigned priority;
    Queue queue;
};

static uint64_t ticks = 0;
static Schedulable current_task{0, 0, Queue::Normal};

void tick() {
    ++ticks;
}

uint64_t uptime_ticks() {
    return ticks;
}

void yield() {
}

void set_priority(unsigned task_id, unsigned priority) {
    if (current_task.id == task_id) {
        current_task.priority = priority;
        current_task.queue = priority > 10 ? Queue::High : priority > 3 ? Queue::Normal : Queue::Low;
    }
}

Schedulable pick_next_task() {
    return current_task;
}
}
