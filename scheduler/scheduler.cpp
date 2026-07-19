#include <stdint.h>

namespace scheduler {
enum class Queue {
    High,
    Normal,
    Low,
};

constexpr unsigned QueueCount = 3;
constexpr unsigned MaxTasksPerQueue = 32;

struct Schedulable {
    unsigned id;
    unsigned priority;
    Queue queue;
};

struct RunQueue {
    Schedulable tasks[MaxTasksPerQueue];
    unsigned head;
    unsigned tail;
};

static uint64_t ticks = 0;
static Schedulable current_task{0, 0, Queue::Normal};
static RunQueue run_queues[QueueCount];

Schedulable pick_next_task();

static unsigned queue_index(Queue queue) {
    return queue == Queue::High ? 0 : queue == Queue::Normal ? 1 : 2;
}

static bool enqueue(Schedulable task) {
    RunQueue& queue = run_queues[queue_index(task.queue)];
    unsigned next = (queue.tail + 1) % MaxTasksPerQueue;
    if (next == queue.head) {
        return false;
    }
    queue.tasks[queue.tail] = task;
    queue.tail = next;
    return true;
}

static bool dequeue(Queue queue_id, Schedulable& task) {
    RunQueue& queue = run_queues[queue_index(queue_id)];
    if (queue.head == queue.tail) {
        return false;
    }
    task = queue.tasks[queue.head];
    queue.head = (queue.head + 1) % MaxTasksPerQueue;
    return true;
}

void tick() {
    ++ticks;
}

uint64_t uptime_ticks() {
    return ticks;
}

void yield() {
    enqueue(current_task);
    current_task = pick_next_task();
}

void set_priority(unsigned task_id, unsigned priority) {
    if (current_task.id == task_id) {
        current_task.priority = priority;
        current_task.queue = priority > 10 ? Queue::High : priority > 3 ? Queue::Normal : Queue::Low;
    }
}

Schedulable pick_next_task() {
    Schedulable next{};
    if (dequeue(Queue::High, next) ||
        dequeue(Queue::Normal, next) ||
        dequeue(Queue::Low, next)) {
        return next;
    }
    return current_task;
}

bool add_task(unsigned task_id, unsigned priority) {
    Queue queue = priority > 10 ? Queue::High : priority > 3 ? Queue::Normal : Queue::Low;
    return enqueue({task_id, priority, queue});
}

void demote_current_task() {
    if (current_task.queue == Queue::High) {
        current_task.queue = Queue::Normal;
    } else if (current_task.queue == Queue::Normal) {
        current_task.queue = Queue::Low;
    }
}
}
