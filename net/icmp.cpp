#include <stdint.h>

namespace net {
struct Ipv4Address {
    uint8_t bytes[4];
};

bool ipv4_send(Ipv4Address destination, uint8_t protocol, const void* payload, unsigned size);

bool ping(Ipv4Address destination) {
    uint8_t echo_request[8] = {8, 0, 0, 0, 0, 1, 0, 1};
    return ipv4_send(destination, 1, echo_request, sizeof(echo_request));
}
}
