
## 2r-8hy5 (claude), 2026-12-14 09:26:14

# 140FDA0C0 Lookup::Map (strided index -> clamped signed-char table -> strided int)

Logic and the loop body match (the clamp must be written nSize >= nIndex ? nIndex : nSize for the cmovae form). The remaining 45 bytes are the header: the original tests the flags word with a memory compare (cmp [rax+0x10],0 / lea / jge) and then reads it again for the size, with the table in rax and data/size in r9/r10. Ours reads the word once (test r9d / jns) and keeps the table in r10. Tried signed int, unsigned with cast, bitfields (30/1/1) and a table local; none brings back the second read.
