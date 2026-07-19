namespace arch {
void init_paging();
}

namespace memory {
constexpr unsigned PageFaultPresent = 1u << 0;
constexpr unsigned PageFaultWrite = 1u << 1;
constexpr unsigned PageFaultUser = 1u << 2;

void init_virtual() {
    arch::init_paging();
}

void map_page(unsigned long long, unsigned long long, unsigned long long) {
}

bool handle_page_fault(unsigned long long fault_address, unsigned error_code) {
    (void)fault_address;
    bool not_present = (error_code & PageFaultPresent) == 0;
    if (!not_present) {
        return false;
    }

    // Demand paging hook: allocate and map the missing page here.
    return true;
}

bool handle_copy_on_write(unsigned long long fault_address, unsigned error_code) {
    (void)fault_address;
    bool write_fault = (error_code & PageFaultWrite) != 0;
    if (!write_fault) {
        return false;
    }

    // COW hook: copy the shared physical page, remap writable, then resume.
    return true;
}
}
