#include <stdint.h>

namespace net {
struct Ipv4Address {
    uint8_t bytes[4];
};

bool ipv4_send(Ipv4Address destination, uint8_t protocol, const void* payload, unsigned size);

enum class TcpState {
    Closed,
    SynSent,
    Established,
    FinWait,
};

struct TcpConnection {
    Ipv4Address remote;
    uint16_t local_port;
    uint16_t remote_port;
    uint32_t sequence;
    uint32_t acknowledge;
    TcpState state;
};

bool tcp_connect(TcpConnection& connection, Ipv4Address remote, uint16_t local_port, uint16_t remote_port) {
    connection.remote = remote;
    connection.local_port = local_port;
    connection.remote_port = remote_port;
    connection.sequence = 1;
    connection.acknowledge = 0;
    connection.state = TcpState::SynSent;
    return ipv4_send(remote, 6, nullptr, 0);
}

bool tcp_send(TcpConnection& connection, const void* payload, unsigned size) {
    if (connection.state != TcpState::Established) {
        return false;
    }
    return ipv4_send(connection.remote, 6, payload, size);
}
}
