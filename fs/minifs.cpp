#include <stdint.h>

namespace fs {
constexpr uint32_t MiniFsMagic = 0x4d465331;
constexpr uint32_t BlockSize = 4096;
constexpr uint32_t JournalMagic = 0x4d4a4e4c;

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

enum class JournalOperation : uint32_t {
    Begin = 1,
    WriteBlock = 2,
    Commit = 3,
};

struct JournalEntry {
    uint32_t magic;
    uint32_t transaction_id;
    JournalOperation operation;
    uint32_t target_block;
    uint32_t checksum;
} __attribute__((packed));

static uint32_t next_transaction = 1;

static uint32_t checksum(const JournalEntry& entry) {
    return entry.magic ^ entry.transaction_id ^
           static_cast<uint32_t>(entry.operation) ^ entry.target_block;
}

bool minifs_probe(const Superblock* superblock) {
    return superblock != nullptr &&
           superblock->magic == MiniFsMagic &&
           superblock->block_size == BlockSize;
}

int minifs_mount(const char*) {
    return 0;
}

JournalEntry journal_begin() {
    JournalEntry entry{JournalMagic, next_transaction++, JournalOperation::Begin, 0, 0};
    entry.checksum = checksum(entry);
    return entry;
}

JournalEntry journal_write_block(uint32_t transaction_id, uint32_t block) {
    JournalEntry entry{JournalMagic, transaction_id, JournalOperation::WriteBlock, block, 0};
    entry.checksum = checksum(entry);
    return entry;
}

JournalEntry journal_commit(uint32_t transaction_id) {
    JournalEntry entry{JournalMagic, transaction_id, JournalOperation::Commit, 0, 0};
    entry.checksum = checksum(entry);
    return entry;
}

bool journal_entry_valid(const JournalEntry& entry) {
    return entry.magic == JournalMagic && entry.checksum == checksum(entry);
}

int minifs_recover(const JournalEntry* entries, unsigned count) {
    unsigned committed = 0;
    for (unsigned i = 0; i < count; ++i) {
        if (!journal_entry_valid(entries[i])) {
            return -1;
        }
        if (entries[i].operation == JournalOperation::Commit) {
            ++committed;
        }
    }
    return static_cast<int>(committed);
}
}
