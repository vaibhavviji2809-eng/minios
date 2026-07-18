#include <stdint.h>

namespace scheduler {
enum class ProcessState {
    Created,
    Ready,
    Running,
    Waiting,
    Terminated,
};

struct Registers {
    uint64_t rip;
    uint64_t rsp;
    uint64_t rflags;
};

struct Process {
    int pid;
    ProcessState state;
    Registers registers;
    void* stack;
    void* page_table;
};
}
