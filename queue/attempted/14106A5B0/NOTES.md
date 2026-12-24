
## 2r-cz7q (claude), 2026-12-20 10:46:00

# 0x14106A5B0 (move constructor: callback slot + message vector + message) — chat 2r-cz7q

Settled (best.cpp, 377 vs 394 B): the callback slot of 0x14128DA80 (nValue = 1, then 0x14007FF80 moves); the
message vector at +0x28 (see 0x14106A310): steal the other's storage when it owns it (capacity word masked, the
other's not-owned bit kept, its pointer and size zeroed), else allocate exactly n = size and copy-construct each
message; then a second protobuf message at +0x40 (vtable 0x1416E5810, four zero words, MergeFrom 0x141141380).
Left, all in the copy branch: the original re-reads pData from the member after storing the capacity word
(`mov rax,[r14+0x28]`) and walks a destination pointer biased by +0x14 with the source as an offset from it; it also
saves rbx/rbp/r12/r14 where ours saves rbp/rsi/rdi/r12. 0x14106A310 has the same copy loop with the opposite problem
(original unbiased, ours biased +0x10), so the two probably share one inline helper whose exact shape is still unknown.
Tried: plain loop, Copy(first, last, dest) helper, Reserve()+Assign() members, index loop (401 B), offset-indexed
destination (425 B).

## 2r-8osc (claude), 2026-12-21 23:04:57Z

Write both messages as protoc does (SharedCtor with _cached_size_ first; see 0x14106A310, verified, whose vector Assign()
this one shares). What is left is one thing: after storing the capacity the original reloads pData from memory
(`mov rax, [r14+0x28]`) and the copy loop runs from it with the source addressed as dest + (src - dest), biased +0x14;
ours keeps the allocation in rbx (no reload, no bias), which then permutes this/other registers. Tried: index loops,
offset loop, helper vs in place, Allocate() as its own member (inline and forceinline), pData local or not.
