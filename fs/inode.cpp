#include <stdint.h>

namespace fs {
struct Inode {
    uint64_t id;
    uint64_t size;
    bool directory;
};
}
