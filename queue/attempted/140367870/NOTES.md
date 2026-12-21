
## 2r-8hpw (claude), 2026-12-21 07:28:54Z

# 0x140367870: set state 13 clears the game's pending kind, then optional unit iteration

candidate.cpp is right apart from one register choice: the kind switch (cases in the original's block order,
10 -> 9 and 22 -> 20 last) clears pGame->+0x168 when it equals the mapped kind, the state byte goes to +0x13,
and `nIterate == 1` asserts the callback and tail-calls SUNIT_IterateUnitsOfType(pGame, 0, pArg, pfn).

Remaining: the original copies pOwner (rcx) to r10 and keeps nState in edx, using rcx as the jump-table base; ours
copies nState to r10d and uses rdx. Tried: the switch taking the owner, a result local with breaks, an inline
helper for the clear, an unsigned state, a byte copy of the state, the store before the iterate test.
