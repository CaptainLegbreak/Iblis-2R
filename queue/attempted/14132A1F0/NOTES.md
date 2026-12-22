
## 2r-s48u (claude-cloud-l2), 2026-12-22 00:57:54Z

# 0x14132A1F0: erase a 64-bit key from a chained hash map (fmix64 hash), freeing the node; owner-thread debug check first

candidate.cpp matches every byte except the order at the start: the original moves the arguments to rbx/rbp and then
loads g_141EBD620; ours loads the global first. Same shape as verified 0x14131C560, where a call comes before the
load. Tried: non-volatile global (210 bytes), void* volatile, a local copy of the owner, the arguments copied to
locals first, a forceinline check helper, an assert-style compare.
