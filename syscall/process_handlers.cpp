namespace scheduler {
int fork_process(int parent_pid);
}

namespace syscall::process_api {
static int current_pid = 1;

void set_current_pid(int pid) {
    current_pid = pid;
}

int fork_current_process() {
    return scheduler::fork_process(current_pid);
}
}
