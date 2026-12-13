
## 2r-whbo (claude), 2026-12-13 07:36:45

If the table (rdx) and its +0 and +8 pointers are set and the 5th argument is below its count (+0x18), call sub_1410247D0(this, table, a3, a4, false, table->values[index], a6) and return on true; otherwise (and on every failed check) tail-call sub_141024780(this).
Residue: the original keeps the table in rdx throughout (index moved through ecx), ours copies it to r10 and uses rdx as scratch (6 bytes longer). Tried the value as a named local.
