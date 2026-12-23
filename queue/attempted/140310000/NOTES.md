
## 2r-l33k (claude), 2026-12-23 21:29:56Z

# 0x140310000 PLAYER_DropGold (chat 2r-l33k)

candidate.cpp is the whole function in D2R's order: GetServerUnit inlined with D2_ASSERT(pGame) and the
verified 0x140377260 defined `static __declspec(noinline)` (the link knew it keeps r8), the negative check as
`(unsigned)nValue > 0x7FFFFFFF` (the original's `cmp ebx,0x7fffffff; ja`), gold and gold-limit checks,
`if (nValue)`, D2_ASSERT(pUnit), DropGoldPiles 0x14032E0A0 with 5 arguments, then per pile StoreOwner when a
player and D2GAME_SetStatOrResetGold inlined (unit gold read before the pile's).
Left: (1) pUnit sits in rbx and nValue in edi where the original has rdi and ebx, all through; (2) the pile
loop: the original reads nCount once (`mov eax,[rsp+30h]; cmp eax,1; jl`), walks a pointer in r14 and counts
r15 down. A copy of nCount (non-original; the link knew no callee writes it) plus a pointer walked beside an int
index gives everything but `test eax,eax; jle` for `cmp eax,1; jl` and the r14 save order;
`for (int i = 1; i <= nPiles; ...)` gives the `cmp eax,1` but moves the r14 save before the call.
Tried for the swap: `pUnit &&` in the loop, the assert before the call, the assert inside GetServerUnit or not.
