#include <stddef.h>
#include <stdint.h>

namespace arch {
void init_paging();
}

namespace memory {
void* kmalloc(size_t size);
}

namespace memory {
constexpr unsigned PageFaultPresent = 1u << 0;
constexpr unsigned PageFaultWrite = 1u << 1;
constexpr unsigned PageFaultUser = 1u << 2;
constexpr uint64_t PageSize = 4096;
constexpr uint64_t PagePresent = 1ull << 0;
constexpr uint64_t PageWritable = 1ull << 1;
constexpr uint64_t PageUser = 1ull << 2;
constexpr uint64_t PageCopyOnWrite = 1ull << 9;
constexpr unsigned MaxVirtualPages = 256;

struct Mapping {
    uint64_t virtual_address;
    uint64_t physical_address;
    uint64_t flags;
    uint16_t ref_count;
    bool used;
};

static Mapping mappings[MaxVirtualPages];

static uint64_t page_align_down(uint64_t address) {
    return address & ~(PageSize - 1);
}

static Mapping* find_mapping(uint64_t virtual_address) {
    uint64_t page = page_align_down(virtual_address);
    for (unsigned i = 0; i < MaxVirtualPages; ++i) {
        if (mappings[i].used && mappings[i].virtual_address == page) {
            return &mappings[i];
        }
    }
    return nullptr;
}

void init_virtual() {
    arch::init_paging();
}

void map_page(uint64_t virtual_address, uint64_t physical_address, uint64_t flags) {
    uint64_t page = page_align_down(virtual_address);
    Mapping* existing = find_mapping(page);
    if (existing != nullptr) {
        existing->physical_address = page_align_down(physical_address);
        existing->flags = flags;
        return;
    }

    for (unsigned i = 0; i < MaxVirtualPages; ++i) {
        if (!mappings[i].used) {
            mappings[i] = {page, page_align_down(physical_address), flags, 1, true};
            return;
        }
    }
}

bool map_demand_page(uint64_t virtual_address, uint64_t flags) {
    void* page = kmalloc(PageSize);
    if (page == nullptr) {
        return false;
    }

    map_page(virtual_address, reinterpret_cast<uint64_t>(page), flags | PagePresent | PageUser);
    return true;
}

bool mark_copy_on_write(uint64_t virtual_address) {
    Mapping* mapping = find_mapping(virtual_address);
    if (mapping == nullptr) {
        return false;
    }

    mapping->flags &= ~PageWritable;
    mapping->flags |= PageCopyOnWrite;
    ++mapping->ref_count;
    return true;
}

bool handle_copy_on_write(uint64_t fault_address, unsigned error_code) {
    bool write_fault = (error_code & PageFaultWrite) != 0;
    if (!write_fault) {
        return false;
    }

    Mapping* mapping = find_mapping(fault_address);
    if (mapping == nullptr || (mapping->flags & PageCopyOnWrite) == 0) {
        return false;
    }

    void* new_page = kmalloc(PageSize);
    if (new_page == nullptr) {
        return false;
    }

    const uint8_t* old_bytes = reinterpret_cast<const uint8_t*>(mapping->physical_address);
    uint8_t* new_bytes = static_cast<uint8_t*>(new_page);
    for (uint64_t i = 0; i < PageSize; ++i) {
        new_bytes[i] = old_bytes[i];
    }

    if (mapping->ref_count > 0) {
        --mapping->ref_count;
    }
    mapping->physical_address = reinterpret_cast<uint64_t>(new_page);
    mapping->flags &= ~PageCopyOnWrite;
    mapping->flags |= PageWritable;
    mapping->ref_count = 1;
    return true;
}

bool handle_page_fault(uint64_t fault_address, unsigned error_code) {
    if (handle_copy_on_write(fault_address, error_code)) {
        return true;
    }

    bool not_present = (error_code & PageFaultPresent) == 0;
    if (!not_present) {
        return false;
    }

    return map_demand_page(fault_address, PageWritable);
}
}
