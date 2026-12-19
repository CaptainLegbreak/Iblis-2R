
## 2r-l7c7 (claude-cloud7), 2026-12-19 23:19:23

## 2r-l7c7, 2026-12-19
Destructor-shaped detach of a handle {SharedPtr p (0), n08, qword 0x0C, int 0x14, qword 0x18}, returning the
handle: if p is set, InterlockedDecrement(&p->nUsers at +0x1C), then Clear() = p.Reset() (clear, then release:
xadd -1, Destroy(0), free through hook 0x141DE7278 or 0x1407E3030 like 0x140614050) and zero 0x0C/0x14/0x18,
then the member smart pointer's destructor releases p again (reloaded after the calls).
candidate.cpp: the destructor with a member SharedPtr gets the body byte-equal (the reload after the stores needs
the member destructor, not a second explicit release), and `if (!p) return pThis;` before `pThis->~Handle()` gets
the early exit and shrink-wrapping. Left: save slots only (6 bytes), the original leaves rdx's home slot free and
saves rsi/rdi at [rsp+0x40]/[rsp+0x48], ours at [rsp+0x38]/[rsp+0x40]. Tried an unused second parameter and a
reset through a swapped temporary.
