#include <stdint.h>

namespace net {
struct Ipv4Address {
    uint8_t bytes[4];
};

bool ipv4_send(Ipv4Address, uint8_t, const void*, unsigned) {
    return false;
}
}
