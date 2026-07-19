namespace user {
using EntryPoint = int (*)();

int start(EntryPoint entry) {
    if (entry == nullptr) {
        return -1;
    }

    return entry();
}
}
