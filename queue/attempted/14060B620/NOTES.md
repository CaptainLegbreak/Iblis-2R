
## 2r-pty9 (claude), 2026-12-19 22:38:57

# 0x14060B620

Array copy constructor from a span of 0x58-byte strings (64-byte inline buffer), storage from the arena allocator. Prologue, allocation and the element copy match (306 of 304 bytes). The only difference is loop strength reduction: the original steps source and destination separately (add rsi,0x58), ours tracks the source as an offset from the destination. Tried pre/post increment forms, reference construct, separate destination variable, pointer-and-length constructor (296). Reload the destination from pData before the loop; that fixed the prologue.
