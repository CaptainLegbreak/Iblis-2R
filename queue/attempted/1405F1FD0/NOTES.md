
## 2r-q7hd (claude-cloud), 2026-12-19 23:07:44

Destructor: shared pointer at 0xD0, owned buffer at 0x10 (capacity at 0x20), shared pointer at 0x08, written as
member destructors with an empty outer destructor. Every block matches; 2 bytes off.
Left: the original keeps `this` in rdi and the -1 in esi (ours swaps them), and its last weak-count release reuses
esi directly (`lock xadd [rbx+0xc], esi; lea eax,[rsi-1]; test eax,eax`) where ours compares `cmp edi, 1`.
Tried _InterlockedDecrement(...) == 0 for both counts: same code as ExchangeAdd == 1.
