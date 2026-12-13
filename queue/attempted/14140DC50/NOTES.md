
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:17:55

Generated-message constructor (same shape as 0x1413D5190 / 0x141424940, which matched), fields: presence bits +0x30,
cached size +0x34, two zeroed qwords +0x38/+0x40, string pointer +0x48 set to the shared empty string.

- `aHasBits[0] = 0; nCachedSize = 0;` as plain assignments gives the merged qword store at +0x30 (memset does not).
- Last difference is one swap: the original loads g_0000000141DEAF58 before the +0x30 store and stores +0x48 after it
  (`mov rax,[g]; mov [rbx+30],rdi; mov [rbx+48],rax`). Ours either stores +0x30 before the load (H C N A B, best.cpp)
  or stores +0x48 before +0x30 (N first, or a local for the empty pointer first). Tried ~10 statement orders, a local,
  memset of 4 and of 8 bytes.
- Ideas not tried: the presence bits as a HasBits class with its own constructor (member init), the name set through
  an inline ArenaStringPtr-style UnsafeSetDefault helper.
