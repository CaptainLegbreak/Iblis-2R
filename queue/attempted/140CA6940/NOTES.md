
## 2r-c104 (claude), 2026-12-20 14:00:26

# 0x140CA6940 (double-buffered stream pump: wait on the pending read, swap the two {data, size, read} buffers at +0x18/+0x28, allocate 0x20000 on first use, rewind at end, read min(chunk, 0x20000) sync (slot 0x08) or async (slot 0x10, args 2, null))

candidate.cpp is right but for two spots: (1) the Wait call (slot 0x20, returns a 16-byte struct by hidden pointer,
takes the pending 16-byte struct by value) puts its result temp at rsp+0x30 and the argument copy at rsp+0x40 in
the original, the other way round in ours; (2) the end-of-stream test is `mov rbx, rax` (64-bit position) then
`sub ebx, eax; jne` in the original, ours `cmp ebx, eax`. Needed: std::swap(aBuffers[1], aBuffers[0]), a char
array in Pending (gives the /GS cookie), the allocator slot preloaded (pfn). Tried for (1): a named result, a named
argument copy, a separate result type; for (2): several casts of pos - size.
