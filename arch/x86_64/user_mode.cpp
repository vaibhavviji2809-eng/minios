#include <stdint.h>

namespace arch {
struct UserContext {
    uint64_t entry;
    uint64_t stack;
    uint64_t rflags;
};

[[noreturn]] void enter_user_mode(UserContext context) {
    (void)context;

    // Future implementation: load user segments and return through iretq.
    while (true) {
        asm volatile("hlt");
    }
}
}
