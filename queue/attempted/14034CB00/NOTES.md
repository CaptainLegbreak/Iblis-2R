
## 2r-8hy5 (claude), 2026-12-14 00:42:41

# 0x14034CB00: scalar deleting destructor (vtable 0x141732528, id release via sub_140253270, allocator Free)

Same 118 bytes and the same instructions; only the scheduling of the prologue differs. The original does
`mov edi,edx; lea rax,[vtbl]; mov rdx,[rcx+0x10]; mov rbx,rcx; mov [rcx],rax` (target in rdx, vtable in rax).
Ours keeps either the vtable store first (lea rax first, target read into rax after) or, reading the target first,
puts the target in rax and the vtable in rcx. Tried: store then read, read then store, a vtable local, nested ifs,
`!(n < 0)`, int flags. Likely the compiler-made vptr reset of a real inline virtual destructor (LTCG ordering),
the same open family as the immediate-store-vs-vtable-store note at the top of MATCHING_LESSONS.
