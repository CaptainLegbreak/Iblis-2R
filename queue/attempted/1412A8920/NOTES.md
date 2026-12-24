
## 2r-5d28 (claude), 2026-12-19 23:18:52

# 1412A8920 wide string append(count, ch)

best.cpp is the library's append with the grow-by step inlined. The body matches instruction for instruction;
only the register saves differ (374 vs 372 bytes): the original saves r12 lazily on the growth path and pushes rbp,
ours pushes r12 and saves rbp in a home slot. Tried: slow path first, wmemset fill, store order swap, the real
std::basic_string with an engine allocator (append is not inlined there). Likely a profile-guided choice.
