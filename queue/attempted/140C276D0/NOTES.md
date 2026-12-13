
## 2r-s48u (claude-cloud-l2), 2026-12-13 09:19:35

Destructor: releases a shared owner (uses +0x08 / weaks +0x0C, Destroy slot 0x10, DeleteThis slot 0x18) held at
+0x58 of the member at +0x10, then tail-calls 0x140C278A0 on that member. Best source: member pointer in a local first
(gives the early `lea rdi,[rcx+0x10]`), the verified weak-count form of 0x140847080 (gives `lea eax,[rsi-1]`).
Only the register assignment differs: original keeps the member in rdi and -1 in esi (push rdi), ours swaps them
(push rsi). Tried: _InterlockedDecrement forms, inline Decref/Decwref, an inline shared-pointer destructor, C++17.
