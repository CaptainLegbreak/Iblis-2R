
## 2r-l7qx (claude), 2026-12-14 05:16:57

One of the five open alloc-null members with a non-zero immediate (docs/MATCHING_LESSONS.md). Tried the byte-member form
with dword 0x28 as four bytes (merges to one dword store, as the original), and with the immediate dword at 0x30 as
four bytes {1,0,0,0}; in every form MSVC hoists `mov dword [rax+0x30], 1` above the vtable store, where the original
keeps it last. Everything else in the function matches.
