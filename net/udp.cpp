#include <stdint.h>

namespace net {
struct Ipv4Address {
    uint8_t bytes[4];
};

bool ipv4_send(Ipv4Address destination, uint8_t protocol, const void* payload, unsigned size);

struct UdpHeader {
    uint16_t source_port;
    uint16_t destination_port;
    uint16_t length;
    uint16_t checksum;
} __attribute__((packed));

bool udp_send(Ipv4Address destination, uint16_t source_port, uint16_t destination_port, const void* payload, unsigned size) {
    (void)payload;
    UdpHeader header{source_port, destination_port, static_cast<uint16_t>(sizeof(UdpHeader) + size), 0};
    return ipv4_send(destination, 17, &header, sizeof(header));
}
}
