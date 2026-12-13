
## 2r-whbo (claude), 2026-12-13 07:27:56

Data-table getter: assert 1 <= nVersion <= 3, then copy the 16 bytes at +0x108 of record nIndex (0x120-byte records at data tables +0x1578) into *pOut.
Equal in shape (inline accessor in the 0x1402FBA60 style); the residue is register choice: the original loads the slot table into r9 (lea r9,[g]; mov r9,[r9+rax*8]) and builds the index in rcx, ours uses rcx for the table and rdx for the index. Tried a direct expression, an inline accessor and member-wise copy.
