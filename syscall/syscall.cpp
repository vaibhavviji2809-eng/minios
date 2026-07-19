#include <stdint.h>

namespace syscall {
namespace process_api {
int fork_current_process();
}

enum Number : uint64_t {
    Write = 1,
    Read = 2,
    Exit = 3,
    Fork = 4,
    Sleep = 5,
};

uint64_t dispatch(uint64_t number, uint64_t a0, uint64_t a1, uint64_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    if (number == Write) {
        return 0;
    }
    if (number == Fork) {
        return static_cast<uint64_t>(process_api::fork_current_process());
    }
    return static_cast<uint64_t>(-1);
}
}
