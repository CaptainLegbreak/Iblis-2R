
## 2r-cz7q (claude), 2026-12-20 02:08:12

# 0x140EDF040 (pooled entry allocation, pools of 0x140EDF150) — chat 2r-cz7q

Settled (best.cpp, 261 vs 259 B): a member returning a ref by value (this unused, hidden return in rdx, first pool
in r8). do/while over the pool chain with a __forceinline Pop() (nFree must be unsigned: `dec [x+0x30]` then reload,
no movsxd), a new pool (0x1158 bytes, align 0x80, hooked allocator 0x141DE7268 or 0x1407E2F70) through placement new
of Pool_140EDF150 linked after the first, one shared `found:` tail that builds the ref (lock inc at +8).

Left: register allocation. The original keeps the pool in rsi and the index in edi (`imul rcx,rdi,0x88` straight
from the movzx), and saves rbx without ever using it — per MATCHING_LESSONS that usually means one more inlined member
call whose `this` got its own register. Ours: pool in rbx, index in esi plus a `mov eax,esi`.
Tried: index as u64 or u8 (much worse), a GetEntry() member, returns instead of the goto (larger).
