namespace ipc {
struct Socket {
    int domain;
    int type;
    int protocol;
};

Socket create_socket(int domain, int type, int protocol) {
    return {domain, type, protocol};
}
}
