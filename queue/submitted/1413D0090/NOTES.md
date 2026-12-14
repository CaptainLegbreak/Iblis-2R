
## 2r-8hy5 (has-bits pass)
- memset(&nUnk0x30,0,4) gives the original's fresh `xor eax,eax; mov [rcx+0x30],eax`.
- A named `Text* pEntry = ppEntries[i]` local stops the reload of [rcx+0x38] before the nLength store.
- Left: 12 bytes. The original keeps the loop index in r9d and the byte offset in r8; ours swaps them. Also ours schedules `xor eax,eax` before the nEntries store. Tried while/for/inline helper/long long index: no change. Likely PGO/LTCG register choice.
