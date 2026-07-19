#include <stdint.h>

namespace net {
struct MacAddress {
    uint8_t bytes[6];
};

struct EthernetFrame {
    MacAddress destination;
    MacAddress source;
    uint16_t ethertype;
    uint8_t payload[1500];
} __attribute__((packed));

bool ethernet_send(const EthernetFrame&) {
    return false;
}
}
