
## 2r-gg31 (claude), 2026-12-12 22:53:01

Linear search of a global {begin, count} vector of 0x18-byte entries for the entry whose first pointer equals *pKey;
on a hit writes that object's +0x10 int to the out parameter and returns true.
Ours keeps the entry's pointer in a register (mov rcx,[rax]; cmp rcx,key) and reuses it on the hit path; the original
compares against memory (cmp [r8],rax) and re-reads [r8] after the hit, iterating in r8 with both globals loaded first.
Tried: inline compare, hoisted key, begin local, break then check end, inline find helper with key by const&.
