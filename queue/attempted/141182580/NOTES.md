
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:38:03

# 0x141182580 (lane 3, 2r-djd1)

Shape: has-bits Clear() of a message-like object: if (flags & 0x3F) clear 16 bytes at +0x18 (memset, gives
xorps/movups); flags = 0; then for each 16-byte element of the array at +8 call sub_140A7D770, re-reading
pObject->pItems after every call; then size = 0. candidate.cpp (pItems re-read in the loop body) matches every
instruction except:
- ours aligns the loop head with a 10-byte nop and materialises the loop's zero separately (xor eax,eax before the
  loop, `mov dword [rcx+0x10],0` immediate); the original has no loop alignment and shares one `xor eax,eax` for
  the flags store, the first compare and the first index. 113 vs 98 bytes.
This looks like PGO block layout (a cold loop is not aligned), which tools/pgo.py does not reproduce.
