#include <stddef.h>

namespace ipc {
struct Message {
    unsigned type;
    char payload[64];
};

struct MessageQueue {
    Message messages[16];
    size_t read_index;
    size_t write_index;
};

bool send(MessageQueue& queue, const Message& message) {
    size_t next = (queue.write_index + 1) % 16;
    if (next == queue.read_index) {
        return false;
    }
    queue.messages[queue.write_index] = message;
    queue.write_index = next;
    return true;
}

bool receive(MessageQueue& queue, Message& message) {
    if (queue.read_index == queue.write_index) {
        return false;
    }
    message = queue.messages[queue.read_index];
    queue.read_index = (queue.read_index + 1) % 16;
    return true;
}
}
