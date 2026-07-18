namespace arch {
void init_paging();
}

namespace memory {
void init_virtual() {
    arch::init_paging();
}
}
