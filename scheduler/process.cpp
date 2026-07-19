#include <stdint.h>

namespace scheduler {
namespace memory_api {
bool mark_copy_on_write(uint64_t virtual_address);
}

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

constexpr unsigned MaxProcesses = 64;
constexpr unsigned MaxSharedPages = 32;

static Process process_table[MaxProcesses];
static bool process_used[MaxProcesses];
static int next_pid = 1;

struct SharedPage {
    uint64_t virtual_address;
};

struct ProcessAddressSpace {
    int pid;
    SharedPage pages[MaxSharedPages];
    unsigned page_count;
};

static ProcessAddressSpace address_spaces[MaxProcesses];

Process* create_process(void* entry, void* stack, void* page_table) {
    for (unsigned i = 0; i < MaxProcesses; ++i) {
        if (!process_used[i]) {
            process_used[i] = true;
            process_table[i] = {
                next_pid++,
                ProcessState::Ready,
                {reinterpret_cast<uint64_t>(entry), reinterpret_cast<uint64_t>(stack), 0x202},
                stack,
                page_table,
            };
            address_spaces[i] = {process_table[i].pid, {}, 0};
            return &process_table[i];
        }
    }
    return nullptr;
}

Process* find_process(int pid) {
    for (unsigned i = 0; i < MaxProcesses; ++i) {
        if (process_used[i] && process_table[i].pid == pid) {
            return &process_table[i];
        }
    }
    return nullptr;
}

bool track_user_page(int pid, uint64_t virtual_address) {
    for (unsigned i = 0; i < MaxProcesses; ++i) {
        if (address_spaces[i].pid == pid && address_spaces[i].page_count < MaxSharedPages) {
            address_spaces[i].pages[address_spaces[i].page_count++] = {virtual_address};
            return true;
        }
    }
    return false;
}

int fork_process(int parent_pid) {
    Process* parent = find_process(parent_pid);
    if (parent == nullptr) {
        return -1;
    }

    Process* child = create_process(reinterpret_cast<void*>(parent->registers.rip),
                                    parent->stack,
                                    parent->page_table);
    if (child == nullptr) {
        return -1;
    }

    for (unsigned i = 0; i < MaxProcesses; ++i) {
        if (address_spaces[i].pid != parent_pid) {
            continue;
        }

        for (unsigned page = 0; page < address_spaces[i].page_count; ++page) {
            uint64_t address = address_spaces[i].pages[page].virtual_address;
            memory_api::mark_copy_on_write(address);
            track_user_page(child->pid, address);
        }
        break;
    }

    child->registers = parent->registers;
    child->state = ProcessState::Ready;
    return child->pid;
}
}
