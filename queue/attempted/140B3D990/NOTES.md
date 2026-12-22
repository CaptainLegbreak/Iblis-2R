
## 2r-cl07 (claude), 2026-12-22 13:33:09Z

# 0x140B3D990

Result: 67 bytes from equal, all register allocation. Grows the entry (40 bytes: 16-byte key, 24-byte value) and chain arrays of the chained hash map used by 0x140B3D650 to max(n, 8), building the bucket array first through 0x140B2FFD0 when it is missing. Each entry is move-constructed into the new array (value fields taken exchange-style: read, zero the source, store), the old value is destroyed (its buffer at +0x18 released through the allocator adapter 0x140B2F0D0, pfn(ctx, p, 0, 0, true, 0, 0)), then the old arrays are freed through allocator slot 4.
Body and loop match after renaming: ours keeps the capacity in r12 and the new entries in r15 (original: r15 and r12), and computes the second size after loading the vtable.
Tried: unsigned long long capacity, sizeof forms, max helper, alloc helper template, local allocator, void* temporaries, declaration order, assignment order, ptr/ref loop forms.
