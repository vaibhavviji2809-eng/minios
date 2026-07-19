#include <stddef.h>
#include <stdint.h>

namespace loader {
constexpr uint8_t ElfMagic0 = 0x7f;
constexpr uint8_t ElfMagic1 = 'E';
constexpr uint8_t ElfMagic2 = 'L';
constexpr uint8_t ElfMagic3 = 'F';
constexpr uint8_t ElfClass64 = 2;
constexpr uint32_t LoadSegment = 1;

struct ElfHeader {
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

bool is_valid_elf64(const ElfImage& image) {
    if (image.size < sizeof(ElfHeader)) {
        return false;
    }

    const ElfHeader* header = reinterpret_cast<const ElfHeader*>(image.bytes);
    return header->ident[0] == ElfMagic0 &&
           header->ident[1] == ElfMagic1 &&
           header->ident[2] == ElfMagic2 &&
           header->ident[3] == ElfMagic3 &&
           header->ident[4] == ElfClass64;
}

const ElfHeader* header(const ElfImage& image) {
    return is_valid_elf64(image) ? reinterpret_cast<const ElfHeader*>(image.bytes) : nullptr;
}

const ProgramHeader* program_header(const ElfImage& image, uint16_t index) {
    const ElfHeader* elf = header(image);
    if (elf == nullptr || index >= elf->program_header_count) {
        return nullptr;
    }

    uint64_t offset = elf->program_header_offset + index * elf->program_header_size;
    if (offset + sizeof(ProgramHeader) > image.size) {
        return nullptr;
    }

    return reinterpret_cast<const ProgramHeader*>(image.bytes + offset);
}
}
