#include <stdint.h>

namespace scheduler {
enum class TaskState {
    Ready,
    Running,
    Blocked,
    Terminated,
};

struct Task {
    uint64_t id;
    TaskState state;
    void* stack_pointer;
};
}
