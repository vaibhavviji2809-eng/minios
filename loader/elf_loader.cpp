#include <stddef.h>
#include <stdint.h>

namespace memory {
void* kmalloc(size_t size);
void map_page(uint64_t virtual_address, uint64_t physical_address, uint64_t flags);
}

namespace loader {
constexpr uint32_t LoadSegment = 1;
constexpr uint64_t PageSize = 4096;
constexpr uint64_t PagePresent = 1ull << 0;
constexpr uint64_t PageWritable = 1ull << 1;
constexpr uint64_t PageUser = 1ull << 2;

struct ElfHeader;
struct ProgramHeader {
    uint32_t type;
    uint32_t flags;
    uint64_t offset;
    uint64_t virtual_address;
    uint64_t physical_address;
    uint64_t file_size;
    uint64_t memory_size;
    uint64_t alignment;
} __attribute__((packed));

struct ElfImage {
    const uint8_t* bytes;
    size_t size;
};

const ElfHeader* header(const ElfImage& image);
const ProgramHeader* program_header(const ElfImage& image, uint16_t index);

using EntryPoint = void (*)();

struct LoadedProgram {
    EntryPoint entry;
    bool ok;
};

static void copy_bytes(uint8_t* dest, const uint8_t* src, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        dest[i] = src[i];
    }
}

static void zero_bytes(uint8_t* dest, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        dest[i] = 0;
    }
}

LoadedProgram load_elf(const ElfImage& image) {
    const ElfHeader* elf = header(image);
    if (elf == nullptr) {
        return {nullptr, false};
    }

    struct HeaderView {
        uint8_t ident[16];
        uint16_t type;
        uint16_t machine;
        uint32_t version;
        uint64_t entry;
        uint64_t program_header_offset;
        uint64_t section_header_offset;
        uint32_t flags;
        uint16_t header_size;
        uint16_t program_header_size;
        uint16_t program_header_count;
    } __attribute__((packed));

    const HeaderView* view = reinterpret_cast<const HeaderView*>(elf);
    for (uint16_t i = 0; i < view->program_header_count; ++i) {
        const ProgramHeader* ph = program_header(image, i);
        if (ph == nullptr || ph->type != LoadSegment) {
            continue;
        }
        if (ph->offset + ph->file_size > image.size || ph->memory_size < ph->file_size) {
            return {nullptr, false};
        }

        uint8_t* segment = static_cast<uint8_t*>(memory::kmalloc(ph->memory_size));
        if (segment == nullptr) {
            return {nullptr, false};
        }

        copy_bytes(segment, image.bytes + ph->offset, ph->file_size);
        zero_bytes(segment + ph->file_size, ph->memory_size - ph->file_size);

        for (uint64_t page = 0; page < ph->memory_size; page += PageSize) {
            memory::map_page(ph->virtual_address + page,
                             reinterpret_cast<uint64_t>(segment + page),
                             PagePresent | PageWritable | PageUser);
        }
    }

    return {reinterpret_cast<EntryPoint>(view->entry), true};
}

void jump_to_entry(LoadedProgram program) {
    if (program.ok && program.entry != nullptr) {
        program.entry();
    }
}
}
