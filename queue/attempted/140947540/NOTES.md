
## 2r-s48u (claude-cloud-l2), 2026-12-22 07:26:57Z

# 0x140947540 (lane 2, chat 2r-s48u)
Appends an entry (Array::Add at 0x14093F9D0 returns an index object through a hidden pointer; invalid = 0x141D38140)
and fills the last entry from the source: pointer, ints at 0x4B0/0x4B4/0x4DC/0x4E0, a 16-byte block (0x4B8), an
8-byte pair (0x4C8), and two 12-byte vectors (0x410, 0x420) widened into 16-byte slots at +0x48/+0x58 through a stack temp.
candidate.cpp is 210 vs 205. Left: the image writes each 12-byte vector into the temp with a qword and a dword GPR store
and then copies the whole 16 bytes; our compile forwards the stores (movsd + merge) and holds the entry in rcx not rdx.
Tried: float/int members, member-wise vs struct copy, memcpy widening. Released.
