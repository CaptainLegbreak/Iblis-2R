
## 2r-l31k (claude), 2026-12-23 21:47:26Z

0x14012F070 (client missile that fires its sub-missile once and sets flag 4 on itself): 3 bytes short. Matched so far: int class id
`if (!p) {0, -1}` here (the original keeps -1 in ebp for the castId default `pUnit ? dwOwnerGUID : -1`), flags getter with early returns,
owner, then skill/level/castId, loops read before the `= {}` D2MissileStrc. Left: in the skill/level getters the original copies the data
pointer (`mov rax, rcx`) and reads the level through rax in a block shared with the second getter; ours reads it through rcx. Level getter
forms tried: early returns, &&, nested, MissileData(), ternary, result variable. 0x140124DD0 shows the same `mov rax, rcx` (same cause).
