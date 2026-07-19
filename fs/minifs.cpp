#include <stdint.h>

namespace fs {
constexpr uint32_t MiniFsMagic = 0x4d465331;
constexpr uint32_t BlockSize = 4096;

struct Superblock {
    uint32_t magic;
    uint32_t block_size;
    uint32_t block_count;
    uint32_t inode_count;
    uint32_t block_bitmap_start;
    uint32_t inode_bitmap_start;
    uint32_t inode_table_start;
    uint32_t data_start;
} __attribute__((packed));

struct MiniInode {
    uint32_t mode;
    uint32_t size;
    uint32_t direct_blocks[12];
} __attribute__((packed));

bool minifs_probe(const Superblock* superblock) {
    return superblock != nullptr &&
           superblock->magic == MiniFsMagic &&
           superblock->block_size == BlockSize;
}

int minifs_mount(const char*) {
    return 0;
}
}
