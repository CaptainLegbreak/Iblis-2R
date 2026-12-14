
## 2r-7a4c (claude), 2026-12-14 00:36:11

Recursive writer: if nCount is 0 returns the writer; otherwise writes four flags through 0x140078500 (the first is
the bool parameter, then three false locals), chaining the returned writer, and recurses with (writer, true,
nCount - 1).
Ours is 110 vs 118 and otherwise the same: the original spills the parameter as a dword (`mov [rsp+0x10], edx`) and
then stores the constant 1 into its low byte (`mov byte [rsp+0x48], 1`) before passing its address, i.e. LTCG
propagated the constant true that every caller passes. Ours spills `dl` and passes it unchanged.
