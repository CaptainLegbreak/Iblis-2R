
## 2r-pty9 (claude), 2026-12-19 23:46:36

Move ctor of a wide-string array. Owned path matches exactly. Non-owned path: allocation, capacity store and per-element move all match in content; best source is 360 vs 362 bytes.
Remaining difference is loop pointer placement and register choice: the original keeps the destination at the element base and the source at +0x10 (its capacity field), ours keeps the destination at +0x10 and the source at +8, which also changes the callee-saved register set (original rbp/rdi/r12/r14, ours rbx/rbp/rsi/r12).
Things tried: placement new (adds a null check), plain or noexcept placement new, inline MoveFrom member (best), separate inline range helper (370), indexed loop (391). Loading the source text pointer before the owned test is required.
