
## 2r-cx7a (claude), 2026-12-23 00:12:35Z

Logic complete: two finds in the map at 0x141D1ED40, then a list of at most five at +0x118 (returns 0/2/5/6). Left: the original saves rdi late (mov [rsp+30h],rdi at +0x4B) and keeps pNode, pObject and the list pointer in rdi; ours takes rdx for pNode. The end of the list is computed again from a reloaded pData but the size kept in a register (mov rdx,rax). A barrier after the search gives the reload but reloads the size too; a volatile first read of pData gives the reload alone but then rbx is saved in the home slot and rdi pushed. Nested and early-return forms, one variable for the three pointers, and walk (6800 variants) tried.
