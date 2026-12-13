
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:35:11

# 0x1415DACF0 notes (lane 2r-s48u)

Best: 99/101 B (candidate.cpp). Shape is the open std::shared_ptr release: owner-register call, then
_Decref/_Decwref on g_141EBD588 (uses +8, weaks +0xC, Destroy slot 2, DeleteThis slot 3).

Two differences remain:
1. Original computes the weak result as `lea eax,[rdi-1]; test eax,eax`; every source form tried
   (`== 0`, `!x`, `ExchangeAdd - 1 == 0`) folds to `cmp edi,1`; `<= 0` gives `sub edi,1`.
2. Original schedules `lea rdx,g_141EBD580` before `mov rcx,rax`; ours is the other order.
Both look like LTCG scheduling/folding. Same family as the other open shared_ptr releases.
