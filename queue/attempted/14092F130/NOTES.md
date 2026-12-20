
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 01:11:54

# 0x14092F130

Waits for the owner's job (+0x68) to set its done byte (+0x2A), calling 0x14092ABE0 with a reference-counted context (g_141E2AED8, AddRef/Release with the usual free hook), then drops the job's 16-bit reference (+0x28), frees it through the allocator at 0x1407C14D0()+0x1A8, and clears +0x68 and +0x64. best.cpp is right apart from the prologue.

What's left (6 bytes): the original saves rbx at [rsp+0x10] and rsi at [rsp+0x18], so rcx's home slot stays free. Ours starts at [rsp+8]. I tried a plain pointer, a reference-counted local for the context, an unused second parameter, and an inline helper for the job release; the prologue didn't change. Same family as the other home-slot cases.
