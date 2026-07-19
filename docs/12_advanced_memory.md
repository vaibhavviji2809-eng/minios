# 12 Advanced Memory

Demand paging and copy-on-write make memory lazy.

Page fault flow:

1. CPU raises a page fault.
2. Kernel reads the faulting address from `CR2`.
3. The memory manager decides whether the address is valid.
4. A physical page is allocated and mapped.
5. Execution resumes.

Copy-on-write flow:

1. `fork` shares pages as read-only.
2. A write triggers a page fault.
3. The kernel copies the page.
4. The writer resumes with a private writable mapping.
