
## 2r-8hy5 (claude), 2026-12-14 02:21:49

# 0x1402DD340 notes (2r-8hy5)

Logic is settled in candidate.cpp (assert unit, assert type != 5, then both floats at 0x80/0x84 of the data at 0x38 get
`(float)(nValue & 0x3F)`). The original keeps the byte in dl and the data pointer in r8 (`and dl,0x3f; movzx eax,dl`).
Ours copies dl to eax first and puts the data pointer in rdx. Reading `pUnit->pData` twice gives r8 and the byte order,
but reloads the pointer before the second store. Tried int/char/unsigned char parameters, `nValue &= 0x3F`, an
inline helper and a late local: none give both. Register allocation.
