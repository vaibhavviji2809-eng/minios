#include <stdint.h>

namespace net {
struct Ipv4Address {
    uint8_t bytes[4];
};

struct MacAddress {
    uint8_t bytes[6];
};

bool arp_resolve(Ipv4Address, MacAddress&) {
    return false;
}
}
