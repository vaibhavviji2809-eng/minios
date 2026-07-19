#include <stddef.h>

namespace ipc {
struct Pipe {
    char buffer[1024];
    size_t read_index;
    size_t write_index;
};

void pipe_init(Pipe& pipe) {
    pipe.read_index = 0;
    pipe.write_index = 0;
}

bool pipe_write(Pipe& pipe, char value) {
    size_t next = (pipe.write_index + 1) % sizeof(pipe.buffer);
    if (next == pipe.read_index) {
        return false;
    }
    pipe.buffer[pipe.write_index] = value;
    pipe.write_index = next;
    return true;
}

bool pipe_read(Pipe& pipe, char& value) {
    if (pipe.read_index == pipe.write_index) {
        return false;
    }
    value = pipe.buffer[pipe.read_index];
    pipe.read_index = (pipe.read_index + 1) % sizeof(pipe.buffer);
    return true;
}
}
