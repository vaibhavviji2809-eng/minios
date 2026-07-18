# 07 Filesystem

Applications should talk to the VFS, not a concrete filesystem.

Initial backends:

- RAMFS for fast development.
- FAT32 for disk image and USB compatibility.
