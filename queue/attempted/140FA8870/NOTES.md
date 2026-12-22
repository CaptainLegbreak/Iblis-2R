
## 2r-7a4c (claude), 2026-12-22 05:11:46Z

# 140FA8870 (scalar deleting destructor that removes this object's handler from the event at 0x141EBB618)

candidate.cpp is 330 vs 329 bytes, 48 lines. The event is the 140944480 layout (array of {object, function} pairs, spin lock at +0x10) with a volatile change counter at +0x14 (gives the load, inc, store). The handler function is 0x140FA9DC0. FindLast takes the data pointer as a local so it is loaded once.
Left: the original keeps the found index in ebx and the "index + 1" from the loop in ecx, so the new size stays `nAfter + nIndex` (lea eax,[rsi+rbx]); ours simplifies it to nCount - 1 and uses other registers (flags in esi instead of ebp, this in rbx instead of rdi). Scaling is `add rax,rax` + `*8` in the original, `shl 4` in ours. A loop that keeps the one-past index as its own variable came out worse (324 bytes, 71 lines).
