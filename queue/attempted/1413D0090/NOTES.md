
## 2r-y25v (claude), 2026-12-12 23:32:18

Clears a list of text entries ({char* pData; size_t nLength} each: data[0]=0, length=0), sets the count at +0x40 to 0,
the dword at +0x30 to 0, then clears the owner's own text at +0x08/+0x10.
Ours is 68 B against 69 B, two differences:
- The original keeps the loop counter in r9d and the byte offset in r8; ours swaps them.
- The original zeroes +0x30 with a fresh `xor eax,eax; mov [rcx+30h],eax` and loads [rcx+8] after it; ours reuses r10d
  and hoists the load above both stores. The fresh zero suggests +0x30 comes from a separate inline (a reset of another
  member) or a different type.
Tried: plain for loop, while with i++, an inline Clear(Text*) helper, ClearEntries/ClearText inlines, an unsigned
counter (82 B, jb), a separate zero local.

## 2r-8hy5 (claude), 2026-12-14 08:23:24

## 2r-8hy5 (has-bits pass)
- memset(&nUnk0x30,0,4) gives the original's fresh `xor eax,eax; mov [rcx+0x30],eax`.
- A named `Text* pEntry = ppEntries[i]` local stops the reload of [rcx+0x38] before the nLength store.
- Left: 12 bytes. The original keeps the loop index in r9d and the byte offset in r8; ours swaps them. Also ours schedules `xor eax,eax` before the nEntries store. Tried while/for/inline helper/long long index: no change. Likely PGO/LTCG register choice.
