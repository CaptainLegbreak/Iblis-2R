
## 2r-lym7 (claude), 2026-12-12 23:14:59

# 0x00000001409DB970
Key check before sub_00000001409DC900: returns 0x25 with no context; with no key the flags get |3;
the key is dropped when flags bit 0 is set; a key whose owner differs from the context's returns 0x23.
Logic is right; the difference is register allocation only. The original computes the dropped-or-kept key
in r10 (`mov r10d, 0` / `cmove r10, rdx`) and moves it to rdx before the tail call. Best (candidate.cpp,
`(nFlags & 1) == 0 ? pKey : nullptr`) gets r10 vs rdx swapped (64 vs 65 bytes). Tried: if/assign, ternary
either way round, flags ternary, a separate flags local, a void* key parameter.
